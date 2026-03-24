#pragma once

#include "tile_protocol.h"

#include <atomic>
#include <csetjmp>
#include <mbgl/map/map_observer.hpp>
#include <string>

// Purpose: expose the child-render crash guard shared by rendering code.
extern thread_local sigjmp_buf g_segv_jmp;
extern thread_local bool g_segv_guard;

// Purpose: install the SIGSEGV handler once before rendering begins.
void installSegfaultHandler();

// Purpose: hold the per-tile render parameters used by the headless renderer.
struct TileParams {
    uint32_t width = 512;
    uint32_t height = 512;
    double lat = 0.0;
    double lon = 0.0;
    double zoom = 12.0;
    double bearing = 0.0;
    double pitch = 0.0;
    double pixelRatio = 1.0;
};

// Purpose: detect when MapLibre finishes rendering a frame.
class RenderObserver : public mbgl::MapObserver {
public:
    void reset() { finished = false; }
    bool isFinished() const { return finished.load(); }
    void onDidFinishRenderingFrame(RenderFrameStatus status) override;

private:
    std::atomic<bool> finished{false};
};

// Purpose: convert z/x/y tile coordinates into the map center used for rendering.
void tileToLatLon(int x, int y, int z, double& lat, double& lon);

// Purpose: parse the HTTP path and extract z/x/y for one tile request.
bool parseTilePath(const std::string& path, TileJob& job);
