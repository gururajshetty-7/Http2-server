
//******************************************************************************************************** */

// #include <iostream>
// #include <nghttp2/asio_http2_server.h>
// #include <boost/asio/ssl/context.hpp>
// #include <openssl/ssl.h>

// #include <mbgl/map/map.hpp>
// #include <mbgl/map/map_options.hpp>
// #include <mbgl/util/image.hpp>
// #include <mbgl/util/run_loop.hpp>

// #include <mbgl/gfx/backend.hpp>
// #include <mbgl/gfx/headless_frontend.hpp>
// #include <mbgl/style/style.hpp>

// #include <cstdlib>
// #include <fstream>

// using namespace nghttp2::asio_http2;
// using namespace nghttp2::asio_http2::server;
// using namespace mbgl;




// struct TileParams {
//     uint32_t    width       = 512;
//     uint32_t    height      = 512;
//     double      lat         = 37.7749;
//     double      lon         = -122.4194;
//     double      zoom        = 12;
//     double      bearing     = 0;
//     double      pitch       = 0;
//     double      pixelRatio  = 1.0;
//     std::string style_url   = "https://localhost:8080/style/style.json?colour=DAY&point=PAPER_CHART&line=LINES&polygon=SYMBOLIZED_BOUNDARIES&no-global-state=true";
// };


// std::string getQueryParam(const std::string& query,
//                           const std::string& key,
//                           const std::string& def)
// {
//     size_t pos = query.find(key + "=");
//     if (pos == std::string::npos) return def;
//     size_t start = pos + key.size() + 1;
//     size_t end   = query.find("&", start);
//     return query.substr(start, end - start);
// }

// std::string getQueryParam(const std::string& query,
//                           const std::string& key,
//                           const std::string& def)
// {
//     size_t pos = query.find(key + "=");
//     if (pos == std::string::npos) return def;
//     size_t start = pos + key.size() + 1;
    
//     // if this is the "style" key, take everything till end (style URL contains & chars)
//     if (key == "style") {
//         return query.substr(start);
//     }

//     size_t end = query.find("&", start);
//     return query.substr(start, end - start);
// }

// TileParams parseQueryParams(const std::string& query)
// {
//     TileParams p;
//     p.width     = std::stoi(getQueryParam(query, "width",   "512"));
//     p.height    = std::stoi(getQueryParam(query, "height",  "512"));
//     p.lat       = std::stod(getQueryParam(query, "lat",     "37.7749"));
//     p.lon       = std::stod(getQueryParam(query, "lon",     "-122.4194"));
//     p.zoom      = std::stod(getQueryParam(query, "zoom",    "12"));
//     p.bearing   = std::stod(getQueryParam(query, "bearing", "0"));
//     p.pitch     = std::stod(getQueryParam(query, "pitch",   "0"));
//     p.style_url = getQueryParam(query, "style",
//                                 "https://localhost:8080/style/style.json?colour=DAY&point=PAPER_CHART&line=LINES&polygon=SYMBOLIZED_BOUNDARIES&no-global-state=true");
//     return p;
// }


// std::string normalizeStyleUrl(const std::string& raw)
// {
//     std::string url = raw;

//     if (url.find("://") == std::string::npos) {
//         if (url[0] != '/') {
//             char cwd[1024];
//             getcwd(cwd, sizeof(cwd));
//             url = std::string(cwd) + "/" + url;
//         }
//         url = "file://" + url;
//     }

//     bool isLocal = (url.rfind("file://", 0) == 0);
//     if (!isLocal) {
//         url += "?t=" + std::to_string(std::time(nullptr));
//     }

//     std::cout << "DEBUG: Final style_url = " << url << std::endl;
//     return url;
// }

// std::string normalizeStyleUrl(const std::string& raw)
// {
//     std::string url = raw;

//     if (url.find("://") == std::string::npos) {
//         if (url[0] != '/') {
//             char cwd[1024];
//             getcwd(cwd, sizeof(cwd));
//             url = std::string(cwd) + "/" + url;
//         }
//         url = "file://" + url;
//     }

//     bool isLocal = (url.rfind("file://", 0) == 0);
//     if (!isLocal) {
//         // If URL already has query params, append with & else use ?
//         bool hasQuery = (url.find("?") != std::string::npos);
//         url += (hasQuery ? "&" : "?");
//         url += "t=" + std::to_string(std::time(nullptr));
//     }

//     std::cout << "DEBUG: Final style_url = " << url << std::endl;
//     return url;
// }


// class BlockingObserver : public mbgl::MapObserver {
// public:
//     std::atomic<bool> finished{false};

//     void onDidFinishRenderingFrame(RenderFrameStatus) override {
//         finished = true;
//     }
// };

// int main() {
//     boost::system::error_code ec;

//     // TLS context
//     boost::asio::ssl::context tls_ctx(boost::asio::ssl::context::tlsv12);
//     tls_ctx.use_certificate_file("../server.crt", boost::asio::ssl::context::pem);
//     tls_ctx.use_private_key_file("../server.key", boost::asio::ssl::context::pem);

//     // HTTP/2 ALPN
// #if (OPENSSL_VERSION_NUMBER >= 0x10002000L)
//     SSL_CTX_set_alpn_select_cb(
//         tls_ctx.native_handle(),
//         [](SSL* ssl, const unsigned char** out, unsigned char* outlen,
//            const unsigned char* in, unsigned int inlen, void* arg) -> int {
//             const unsigned char alpn_h2[] = {2, 'h', '2'};
//             if (SSL_select_next_proto((unsigned char**)out, outlen,
//                                       alpn_h2, sizeof(alpn_h2),
//                                       in, inlen) == OPENSSL_NPN_NEGOTIATED) {
//                 return SSL_TLSEXT_ERR_OK;
//             }
//             return SSL_TLSEXT_ERR_NOACK;
//         },
//         nullptr);
// #endif

//     http2 server;

//     // Simple test route
//     server.handle("/test", [](const request& req, const response& res) {
//         res.write_head(200);
//         res.end("Hello HTTPS HTTP/2 Test Page Working!\n");
//     });

//     // Root route
//     server.handle("/", [](const request& req, const response& res) {
//         res.write_head(200);
//         res.end("Hello HTTPS HTTP/2 Root Page Working!\n");
//     });



//     server.handle("/get_tile", [](const request& req, const response& res)
//     {
//         try {
//             std::string query = req.uri().raw_query;
//             std::cout << "DEBUG: raw_query = " << query << std::endl;

//             TileParams  p         = parseQueryParams(query);
//             std::string style_url = normalizeStyleUrl(p.style_url);

//             // ----------------- MapLibre Setup -----------------
//             util::RunLoop loop;
//             HeadlessFrontend frontend({p.width, p.height}, p.pixelRatio);
//             BlockingObserver obs;
//             Map map(
//                 frontend,
//                 obs,
//                 MapOptions()
//                     .withMapMode(MapMode::Static)
//                     .withSize(frontend.getSize())
//                     .withPixelRatio(p.pixelRatio),
//                 ResourceOptions().withApiKey("")
//             );

//             // Load style
//             map.getStyle().loadURL(style_url);

//             // Apply camera
//             map.jumpTo(CameraOptions()
//                 .withCenter(LatLng{p.lat, p.lon})
//                 .withZoom(p.zoom)
//                 .withBearing(p.bearing)
//                 .withPitch(p.pitch));
//             std::cout << "DEBUG: Camera applied" << std::endl;

//             // ----------------- Blocking wait -----------------
//             for (int i = 0; i < 60 && !obs.finished; i++) {
//                 frontend.render(map);
//                 std::this_thread::sleep_for(std::chrono::milliseconds(30));
//             }

//             // Final render
//             PremultipliedImage img = frontend.render(map).image;
//             std::string pngData = encodePNG(img);
//             std::cout << "DEBUG: Final image rendered, size=" << pngData.size() << std::endl;

//             // ----------------- Send PNG -----------------
//             nghttp2::asio_http2::header_map headers;
//             headers.emplace("content-type",   nghttp2::asio_http2::header_value{"image/png", false});
//             headers.emplace("content-length", nghttp2::asio_http2::header_value{std::to_string(pngData.size()), false});
//             res.write_head(200, headers);
//             res.end(pngData);
//         }
//         catch (std::exception& e) {
//             std::cout << "ERROR: " << e.what() << std::endl;
//             res.write_head(500);
//             res.end(std::string("Error: ") + e.what());
//         }
//     });


//     std::cout << "HTTPS HTTP/2 Server running at https://localhost:3443\n";

//     if (server.listen_and_serve(ec, tls_ctx, "0.0.0.0", "3443")) {
//         std::cerr << "Error: " << ec.message() << std::endl;
//     }

//     return 0;
// }

//******************************************************************************************************************** */



#include <iostream>
#include <nghttp2/asio_http2_server.h>
#include <boost/asio/ssl/context.hpp>
#include <openssl/ssl.h>

#include <mbgl/map/map.hpp>
#include <mbgl/map/map_options.hpp>
#include <mbgl/util/image.hpp>
#include <mbgl/util/run_loop.hpp>
#include <mbgl/gfx/backend.hpp>
#include <mbgl/gfx/headless_frontend.hpp>
#include <mbgl/style/style.hpp>

#include <cstdlib>
#include <fstream>
#include <atomic>
#include <thread>
#include <chrono>
#include <cmath>
#include <mutex>

using namespace nghttp2::asio_http2;
using namespace nghttp2::asio_http2::server;
using namespace mbgl;

struct TileParams {
    uint32_t width      = 512;
    uint32_t height     = 512;
    double   lat        = 37.7749;
    double   lon        = -122.4194;
    double   zoom       = 12;
    double   bearing    = 0;
    double   pitch      = 0;
    double   pixelRatio = 1.0;
};

class BlockingObserver : public mbgl::MapObserver {
public:
    std::atomic<bool> finished{false};
    void reset() { finished = false; }
    void onDidFinishRenderingFrame(RenderFrameStatus) override {
        finished = true;
    }
};

struct MapContext {
    util::RunLoop    loop;
    HeadlessFrontend frontend;
    BlockingObserver obs;
    Map              map;

    MapContext(const TileParams& p)
        : frontend({p.width, p.height}, p.pixelRatio)
        , map(frontend, obs,
              MapOptions()
                  .withMapMode(MapMode::Static)
                  .withSize(frontend.getSize())
                  .withPixelRatio(p.pixelRatio),
              ResourceOptions().withApiKey(""))
    {}
};

// ---------------- GLOBAL PERSISTENT CONTEXT ------------------
static std::unique_ptr<MapContext> GLOBAL_CTX;
static bool GLOBAL_STYLE_LOADED = false;
static std::mutex GLOBAL_RENDER_LOCK;
// -------------------------------------------------------------

void tileToLatLon(int x, int y, int z, double& lat, double& lon)
{
    int n = 1 << z;
    lon   = (x + 0.5) / n * 360.0 - 180.0;
    double lat_rad = std::atan(std::sinh(M_PI * (1.0 - 2.0 * (y + 0.5) / n)));
    lat = lat_rad * 180.0 / M_PI;
}

std::string getQueryParam(const std::string& query,
                          const std::string& key,
                          const std::string& def)
{
    size_t pos = query.find(key + "=");
    if (pos == std::string::npos) return def;

    size_t start = pos + key.size() + 1;
    if (key == "style") {
        return query.substr(start);
    }

    size_t end = query.find("&", start);
    return query.substr(start, end - start);
}

TileParams parseQueryParams(const std::string& query)
{
    TileParams p;
    p.width   = std::stoi(getQueryParam(query, "width",   "512"));
    p.height  = std::stoi(getQueryParam(query, "height",  "512"));
    p.bearing = std::stod(getQueryParam(query, "bearing", "0"));
    p.pitch   = std::stod(getQueryParam(query, "pitch",   "0"));
    return p;
}

std::string normalizeStyleUrl(const std::string& raw)
{
    std::string url = raw;

    if (url.find("://") == std::string::npos) {
        if (url[0] != '/') {
            char cwd[1024];
            getcwd(cwd, sizeof(cwd));
            url = std::string(cwd) + "/" + url;
        }
        url = "file://" + url;
    }

    bool isLocal = (url.rfind("file://", 0) == 0);
    if (!isLocal) {
        bool hasQuery = (url.find("?") != std::string::npos);
        url += (hasQuery ? "&" : "?");
        url += "t=" + std::to_string(std::time(nullptr));
    }

    std::cout << "DEBUG: Final style_url = " << url << std::endl;
    return url;
}

std::string renderTile(HeadlessFrontend& frontend, Map& map)
{
    PremultipliedImage img = frontend.render(map).image;
    std::string pngData = encodePNG(img);
    return pngData;
}

void sendPng(const response& res, const std::string& pngData)
{
    nghttp2::asio_http2::header_map headers;
    headers.emplace("content-type",   nghttp2::asio_http2::header_value{"image/png", false});
    headers.emplace("content-length", nghttp2::asio_http2::header_value{std::to_string(pngData.size()), false});
    res.write_head(200, headers);
    res.end(pngData);
}

int main() {
    boost::system::error_code ec;

    // TLS
    boost::asio::ssl::context tls_ctx(boost::asio::ssl::context::tlsv12);
    tls_ctx.use_certificate_file("../server.crt", boost::asio::ssl::context::pem);
    tls_ctx.use_private_key_file("../server.key",  boost::asio::ssl::context::pem);

#if (OPENSSL_VERSION_NUMBER >= 0x10002000L)
    SSL_CTX_set_alpn_select_cb(
        tls_ctx.native_handle(),
        [](SSL*, const unsigned char** out, unsigned char* outlen,
           const unsigned char* in, unsigned int inlen, void*) -> int {
            const unsigned char alpn_h2[] = {2, 'h', '2'};
            if (SSL_select_next_proto((unsigned char**)out, outlen,
                                      alpn_h2, sizeof(alpn_h2),
                                      in, inlen) == OPENSSL_NPN_NEGOTIATED) {
                return SSL_TLSEXT_ERR_OK;
            }
            return SSL_TLSEXT_ERR_NOACK;
        },
        nullptr);
#endif

    std::string style_url = normalizeStyleUrl(
        "https://localhost:8080/style/style.json?colour=DAY&point=PAPER_CHART&line=LINES&polygon=SYMBOLIZED_BOUNDARIES&no-global-state=true"
    );

    http2 server;
    boost::asio::io_context ioc;

    // Keep io_context alive even when there's no pending work
    auto work_guard = boost::asio::make_work_guard(ioc);

    // Run io_context on a separate thread
    std::thread io_thread([&ioc]() {
        ioc.run();
    });

    server.handle("/", [](const request&, const response& res) {
        res.write_head(200);
        res.end("Root OK\n");
    });

    server.handle("/test", [](const request&, const response& res) {
        res.write_head(200);
        res.end("Test OK\n");
    });

    server.handle("/get_tile/", [&](const request& req, const response& res)
    {
        std::cout<<"inside get_tile handler1,"<<std::endl;

        // sleep(5);
        // res.write_head(200);
        // res.end("Hello after 5 seconds!\n");

        // auto& io = res.io_service();
        // // auto res_ptr = std::make_shared<const response*>(&res); // <-- Create shared_ptr to response

            // Create a timer associated with io_service
        // auto timer = std::make_shared<boost::asio::steady_timer>(ioc);

        // // Set timer for 5 seconds
        // timer->expires_after(std::chrono::seconds(5));
        // std::cout<<"inside get_tile handler2,"<<std::endl;

        // // Asynchronous wait
        // timer->async_wait([&res, timer](const boost::system::error_code &timer_ec) {
        //     std::cout<<"inside get_tile handler3,"<<std::endl;

        //     if (!timer_ec) {
        //         res.write_head(200);
        //         res.end("Hello after 5 seconds!\n");
        //     }
        // });

        // std::cout<<"inside get_tile handler4,"<<std::endl;

        try {
            std::lock_guard<std::mutex> lock(GLOBAL_RENDER_LOCK);

            std::string path  = req.uri().path;
            std::string query = req.uri().raw_query;
            TileParams  p     = parseQueryParams(query);
            std::string final_style = style_url;

            int z, x, y;
            if (sscanf(path.c_str(), "/get_tile/%d/%d/%d", &z, &x, &y) == 3) {
                double lat, lon;
                tileToLatLon(x, y, z, lat, lon);
                p.lat  = lat;
                p.lon  = lon;
                p.zoom = z;
            } else {
                std::string style_path = getQueryParam(query, "style", "");
                if (style_path.empty()) {
                    res.write_head(400);
                    res.end("Bad Request");
                    return;
                }
                final_style = normalizeStyleUrl(style_path);
            }

            // ---------- GLOBAL CONTEXT INITIALIZE ONCE ----------
            if (!GLOBAL_CTX) {
                GLOBAL_CTX = std::make_unique<MapContext>(p);
            }

            if (!GLOBAL_STYLE_LOADED) {
                GLOBAL_CTX->map.getStyle().loadURL(final_style);
                GLOBAL_STYLE_LOADED = true;
            }
            // -----------------------------------------------------

            GLOBAL_CTX->map.jumpTo(CameraOptions()
                .withCenter(LatLng{p.lat, p.lon})
                .withZoom(p.zoom)
                .withBearing(p.bearing)
                .withPitch(p.pitch));

            
            std::string png = renderTile(GLOBAL_CTX->frontend, GLOBAL_CTX->map);

            std::cout<<"inside get_tile handler2,"<<std::endl;
            sendPng(res, png);
            std::cout<<"inside get_tile handler3,"<<std::endl;

        }
        catch (std::exception& e) {
            std::cout << "ERROR: " << e.what() << std::endl;
            res.write_head(500);
            res.end(std::string("Error: ") + e.what());
        }
    });

    std::cout << "HTTPS HTTP/2 running at https://localhost:3443\n";

    // boost::asio::io_context io;

    if (server.listen_and_serve(ec, tls_ctx, "0.0.0.0", "3443")) {
        std::cerr << "Error: " << ec.message() << std::endl;
    }


    std::cout << "HTTPS HTTP/2 ran at https://localhost:3443\n";

    // io.run();

    return 0;
}



