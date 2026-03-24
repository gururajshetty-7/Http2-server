#include "render_support.h"

#include <cmath>
#include <cstdio>
#include <csignal>
#include <stdexcept>

thread_local sigjmp_buf g_segv_jmp;
thread_local bool g_segv_guard = false;

namespace {

// Purpose: recover from renderer segfaults inside a child process instead of crashing the parent.
void sigsegv_handler(int) {
    if (g_segv_guard) {
        g_segv_guard = false;
        siglongjmp(g_segv_jmp, 1);
    }
    signal(SIGSEGV, SIG_DFL);
    raise(SIGSEGV);
}

}  // namespace

void installSegfaultHandler()
{
    signal(SIGSEGV, sigsegv_handler);
}

void RenderObserver::onDidFinishRenderingFrame(RenderFrameStatus status)
{
    if (status.mode == RenderMode::Full && !status.needsRepaint) {
        finished = true;
    }
}

void tileToLatLon(int x, int y, int z, double& lat, double& lon)
{
    int n = 1 << z;
    lon = (x + 0.5) / n * 360.0 - 180.0;
    double latRad = std::atan(std::sinh(M_PI * (1.0 - 2.0 * (y + 0.5) / n)));
    lat = latRad * 180.0 / M_PI;
}

bool parseTilePath(const std::string& path, TileJob& job)
{
    int z = 0, x = 0, y = 0;
    if (sscanf(path.c_str(), "/get_tile/%d/%d/%d", &z, &x, &y) != 3) return false;
    job.z = z;
    job.x = x;
    job.y = y;
    return true;
}
