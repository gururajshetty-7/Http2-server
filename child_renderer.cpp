#include "child_renderer.h"

#include "tile_protocol.h"

#include <chrono>
#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <mbgl/gfx/headless_frontend.hpp>
#include <mbgl/map/map.hpp>
#include <mbgl/map/map_options.hpp>
#include <mbgl/style/style.hpp>
#include <mbgl/util/image.hpp>
#include <mbgl/util/run_loop.hpp>
#include <stdexcept>
#include <thread>
#include <unistd.h>

using namespace mbgl;

struct ChildRenderer::Context {
    // Purpose: bundle one child's persistent MapLibre objects together.
    util::RunLoop loop;
    HeadlessFrontend frontend;
    RenderObserver observer;
    Map map;
    bool styleLoaded = false;
    uint32_t width = 0;
    uint32_t height = 0;
    double pixelRatio = 1.0;

    explicit Context(const TileParams& params)
        : frontend({params.width, params.height}, params.pixelRatio)
        , map(frontend, observer,
              MapOptions()
                  .withMapMode(MapMode::Static)
                  .withSize(frontend.getSize())
                  .withPixelRatio(params.pixelRatio),
              ResourceOptions().withApiKey(""))
        , width(params.width)
        , height(params.height)
        , pixelRatio(params.pixelRatio)
    {}
};

// namespace {

// // Purpose: read the child render deadline from env without mixing it into setjmp-sensitive locals.
// int childRenderWaitMs()
// {
//     int renderWaitMs = 700;
//     if (const char* env = std::getenv("RENDER_WAIT_MS")) {
//         try {
//             int value = std::stoi(env);
//             if (value > 0) renderWaitMs = value;
//         } catch (...) {
//         }
//     }
//     return renderWaitMs;
// }

// }  // namespace

ChildRenderer::ChildRenderer(const std::string& styleUrl)
    : styleUrl_(styleUrl)
{
    recreateContext(defaultParams_);
}

std::string ChildRenderer::renderTile(const TileJob& job)
{

    TileParams params = defaultParams_;
    tileToLatLon(job.x, job.y, job.z, params.lat, params.lon);
    params.zoom = job.z;

    if (!ctx_ ||
        ctx_->width != params.width ||
        ctx_->height != params.height ||
        std::abs(ctx_->pixelRatio - params.pixelRatio) > 1e-9) {
        recreateContext(params);
    }

    if (!ctx_->styleLoaded) {
        ctx_->map.getStyle().loadURL(styleUrl_);
        ctx_->styleLoaded = true;
        std::cout << "[CHILD " << getpid() << "] style loaded\n";
    }

    g_segv_guard = true;
    if (sigsetjmp(g_segv_jmp, 1) != 0) {
        g_segv_guard = false;
        recreateContext(params);
        throw std::runtime_error("Child renderer recovered from segfault");
    }

    // ctx_->observer.reset();
    ctx_->map.jumpTo(
        CameraOptions()
            .withCenter(LatLng{params.lat, params.lon})
            .withZoom(params.zoom)
            .withBearing(params.bearing)
            .withPitch(params.pitch));

    // auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(childRenderWaitMs());
    PremultipliedImage image;
    // int count = 0;
    // while (true) {
        // count++;
        ctx_->loop.runOnce();
        auto rendered = ctx_->frontend.render(ctx_->map);
        image = std::move(rendered.image);
        // if (ctx_->observer.isFinished())
        // {
        //     std::cout << "[CHILD " << getpid() << "] render finished after "
        //               << count << " loop count"
        //               << " observer finished\n";
        //     break;
        // }

        // if (std::chrono::steady_clock::now() >= deadline) 
        // {
        //     std::cout << "[CHILD " << getpid() << "] render finished after "
        //               << count << " loop count"
        //               << " deadline reached\n";
        //     break;
        // }

    //     std::this_thread::sleep_for(std::chrono::milliseconds(10));
    // }

        g_segv_guard = false;
        return encodePNG(image);
}

void ChildRenderer::recreateContext(const TileParams& params)
{
    ctx_ = std::make_unique<Context>(params);
    std::cout << "[CHILD " << getpid() << "] headless context ready\n";
}

namespace {

// Purpose: write the full byte sequence to the pipe without losing partial writes.
bool writeAll(int fd, const void* data, size_t size)
{
    const char* ptr = static_cast<const char*>(data);
    size_t written = 0;
    while (written < size) {
        ssize_t n = write(fd, ptr + written, size - written);
        if (n < 0) {
            if (errno == EINTR) continue;
            return false;
        }
        if (n == 0) return false;
        written += static_cast<size_t>(n);
    }
    return true;
}

// Purpose: read exactly the requested byte count from the pipe for framed messages.
bool readAll(int fd, void* data, size_t size)
{
    char* ptr = static_cast<char*>(data);
    size_t readBytes = 0;
    while (readBytes < size) {
        ssize_t n = read(fd, ptr + readBytes, size - readBytes);
        if (n < 0) {
            if (errno == EINTR) continue;
            return false;
        }
        if (n == 0) return false;
        readBytes += static_cast<size_t>(n);
    }
    return true;
}

}  // namespace

void childRenderLoop(int readFd, int writeFd, const std::string& styleUrl)
{
    // Purpose: child waits for z/x/y jobs, renders, and streams PNG bytes back.
    ChildRenderer renderer(styleUrl);
    while (true) {
        TileJobWire job;
        if (!readAll(readFd, &job, sizeof(job))) break;
        if (job.requestId == 0) break;

        std::cout << "[CHILD " << getpid() << "] z/x/y="
                  << job.z << "/" << job.x << "/" << job.y << "\n";

        TileReplyHeader header;
        header.requestId = job.requestId;
        std::string payload;
        // Purpose: measure time spent inside the child renderer.
        auto renderStart = std::chrono::steady_clock::now();
        try {
            payload = renderer.renderTile({job.requestId, job.z, job.x, job.y});
            header.status = 200;
            header.payloadSize = static_cast<uint32_t>(payload.size());
        } catch (const std::exception& e) {
            payload = std::string("Child render failed: ") + e.what();
            header.status = 500;
            header.payloadSize = static_cast<uint32_t>(payload.size());
            // Purpose: keep child failure handling minimal and avoid unsafe in-process resets.
            std::cerr << "[CHILD " << getpid() << "] " << payload << "\n";
        }
        header.renderMs = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - renderStart).count();
        std::cout << "[CHILD " << getpid() << "] render_ms=" << header.renderMs
                  << " req=" << header.requestId << "\n";

        if (!writeAll(writeFd, &header, sizeof(header))) break;
        if (header.payloadSize > 0 && !writeAll(writeFd, payload.data(), payload.size())) break;
    }

    close(readFd);
    close(writeFd);
    _exit(0);
}
