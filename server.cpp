#include "process_pool.h"
#include "render_support.h"
#include "thread_pool.h"
#include "tile_protocol.h"

#include <boost/asio/post.hpp>
#include <boost/asio/ssl/context.hpp>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <atomic>
#include <nghttp2/asio_http2_server.h>
#include <openssl/ssl.h>
#include <sstream>
#include <string>
#include <thread>
#include <unistd.h>

using namespace nghttp2::asio_http2;
using namespace nghttp2::asio_http2::server;

// Purpose: keep response state alive until the async send finishes.
struct ResponseContext {
    const response* res = nullptr;
    boost::asio::io_service* io = nullptr;
    std::atomic<bool> closed{false};
    std::chrono::steady_clock::time_point createdAt = std::chrono::steady_clock::now();
};

// Purpose: read one static file so the server can serve the browser shell.
std::string readFile(const std::string& path)
{
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) return "";
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

// Purpose: choose a content type for the small set of files this server exposes.
std::string mimeType(const std::string& path)
{
    auto endsWith = [](const std::string& s, const std::string& suffix) {
        return s.size() >= suffix.size() &&
               s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
    };
    if (endsWith(path, ".html")) return "text/html";
    if (endsWith(path, ".png")) return "image/png";
    return "text/plain";
}

// Purpose: send one static file back to the browser.
void sendFile(const response& res, const std::string& filePath)
{
    std::string content = readFile(filePath);
    if (content.empty()) {
        res.write_head(404);
        res.end("Not Found");
        return;
    }
    header_map headers;
    headers.emplace("content-type", header_value{mimeType(filePath), false});
    headers.emplace("content-length", header_value{std::to_string(content.size()), false});
    res.write_head(200, headers);
    res.end(content);
}

// Purpose: send a PNG tile response with browser-friendly headers.
void sendPng(const response& res, const std::string& pngData)
{
    header_map headers;
    headers.emplace("content-type", header_value{"image/png", false});
    headers.emplace("content-length", header_value{std::to_string(pngData.size()), false});
    headers.emplace("cache-control", header_value{"public, max-age=3600", false});
    headers.emplace("access-control-allow-origin", header_value{"*", false});
    res.write_head(200, headers);
    res.end(pngData);
}

// Purpose: send a plain-text error response to the browser.
void sendError(const response& res, int code, const std::string& msg)
{
    header_map headers;
    headers.emplace("access-control-allow-origin", header_value{"*", false});
    res.write_head(code, headers);
    res.end(msg);
}

// Purpose: normalize local-vs-remote style paths into a MapLibre-readable URL.
std::string normalizeStyleUrl(const std::string& raw)
{
    std::string url = raw;
    if (url.find("://") == std::string::npos) {
        if (url[0] != '/') {
            char cwd[1024];
            if (getcwd(cwd, sizeof(cwd)) != nullptr) {
                url = std::string(cwd) + "/" + url;
            }
        }
        url = "file://" + url;
    }
    return url;
}

int main()
{
    // Purpose: install the renderer crash guard before any child processes start.
    installSegfaultHandler();

    boost::system::error_code ec;

    int workerCount = std::max(1u, std::thread::hardware_concurrency());
    if (const char* env = std::getenv("WORKER_COUNT")) {
        try {
            int value = std::stoi(env);
            if (value > 0) workerCount = value;
        } catch (...) {
        }
    }

    // Purpose: keep default child-process fanout low enough to avoid hammering remote sources on cold start.
    int processCount = std::min(4, workerCount);
    if (const char* env = std::getenv("PROCESS_COUNT")) {
        try {
            int value = std::stoi(env);
            if (value > 0) processCount = value;
        } catch (...) {
        }
    }
    const bool warmupRenderers = (std::getenv("WARMUP_RENDERERS") != nullptr);
    const bool logTiles = (std::getenv("LOG_TILES") != nullptr);
    const bool logThreads = (std::getenv("LOG_THREADS") != nullptr);

    boost::asio::ssl::context tlsCtx(boost::asio::ssl::context::tlsv12);
    tlsCtx.use_certificate_file("../server.crt", boost::asio::ssl::context::pem);
    tlsCtx.use_private_key_file("../server.key", boost::asio::ssl::context::pem);

#if (OPENSSL_VERSION_NUMBER >= 0x10002000L)
    // Purpose: negotiate HTTP/2 during TLS handshake.
    SSL_CTX_set_alpn_select_cb(
        tlsCtx.native_handle(),
        [](SSL*, const unsigned char** out, unsigned char* outlen,
           const unsigned char* in, unsigned int inlen, void*) -> int {
            const unsigned char h2[] = {2, 'h', '2'};
            if (SSL_select_next_proto((unsigned char**)out, outlen,
                                      h2, sizeof(h2),
                                      in, inlen) == OPENSSL_NPN_NEGOTIATED) {
                return SSL_TLSEXT_ERR_OK;
            }
            return SSL_TLSEXT_ERR_NOACK;
        },
        nullptr);
#endif

    std::string styleUrl = normalizeStyleUrl(
        // "https://10.4.71.156:9090/style/style.json"
        "https://localhost:8080/style/style.json"
        "?colour=DAY&point=PAPER_CHART&line=LINES"
        "&polygon=SYMBOLIZED_BOUNDARIES&no-global-state=true"
    );
    std::string webDir = "../web/";

    // Purpose: renderer processes must be forked before the parent becomes multithreaded.
    ProcessPool processPool(processCount, styleUrl);
    // Purpose: optional warmup keeps startup lighter unless explicitly enabled.
    if (warmupRenderers) {
        processPool.warmup();
    }

    http2 server;
    server.num_threads(workerCount);
    // Purpose: run parent-side scheduling work without blocking request threads.
    ThreadPool pool(workerCount);

    server.handle("/", [&webDir](const request& req, const response& res) {
        if (req.uri().path == "/") {
            sendFile(res, webDir + "index.html");
        } else {
            res.write_head(404);
            res.end("Not Found");
        }
    });

    server.handle("/get_tile/", [&](const request& req, const response& res) {
        if (logThreads) {
            std::cout << "[THREAD] get_tile handler thread id = "
                      << std::this_thread::get_id() << "\n";
        }

        if (req.method() == "OPTIONS") {
            header_map headers;
            headers.emplace("access-control-allow-origin", header_value{"*", false});
            headers.emplace("access-control-allow-methods", header_value{"GET, OPTIONS", false});
            headers.emplace("access-control-allow-headers", header_value{"*", false});
            res.write_head(204, headers);
            res.end();
            return;
        }

        std::string path = req.uri().path;
        std::string query = req.uri().raw_query;
        if (logTiles) {
            std::cout << "[REQ] " << path;
            if (!query.empty()) std::cout << "?" << query;
            std::cout << "\n";
        }

        TileJob job;
        if (!parseTilePath(path, job)) {
            sendError(res, 400, "Bad Request: path must be /get_tile/z/x/y");
            return;
        }

        auto ctx = std::make_shared<ResponseContext>();
        ctx->res = &res;
        ctx->io = &res.io_service();
        res.on_close([ctx](uint32_t) {
            ctx->closed = true;
            ctx->res = nullptr;
            ctx->io = nullptr;
        });

        static std::atomic<uint64_t> nextRequestId{0};
        job.requestId = ++nextRequestId;

        pool.post([job, ctx, &processPool]() {
            // Purpose: measure how long the job waits in the parent queue before work begins.
            auto workerStart = std::chrono::steady_clock::now();
            auto queueMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                workerStart - ctx->createdAt).count();
            std::cout << "[WORKER] queue req=" << job.requestId
                      << " thread=" << std::this_thread::get_id()
                      << " z/x/y=" << job.z << "/" << job.x << "/" << job.y
                      << " queue_ms=" << queueMs << "\n";

            TileReply reply = processPool.renderTile(job);

            if (ctx->closed || ctx->io == nullptr) return;
            // Purpose: measure time from request arrival until final send on the io thread.
            boost::asio::post(*ctx->io, [ctx, reply = std::move(reply)]() {
                if (ctx->closed || ctx->res == nullptr) return;
                auto sendMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::steady_clock::now() - ctx->createdAt).count();
                std::cout << "[SEND] req=" << reply.requestId
                          << " status=" << reply.status
                          << " total_ms=" << sendMs
                          << " child_render_ms=" << reply.renderMs
                          << " bytes=" << reply.payload.size() << "\n";
                if (reply.status != 200) {
                    sendError(*ctx->res, reply.status,
                              reply.payload.empty() ? "Process render failed" : reply.payload);
                } else {
                    sendPng(*ctx->res, reply.payload);
                }
            });
        });
    });

    std::cout << "[SERVER] https://0.0.0.0:3443\n";
    std::cout << "[WEB]    Open https://localhost:3443 in browser\n";

    if (server.listen_and_serve(ec, tlsCtx, "0.0.0.0", "3443")) {
        std::cerr << "[ERROR] " << ec.message() << "\n";
    }

    return 0;
}
