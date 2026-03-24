#pragma once

#include "render_support.h"

#include <memory>
#include <string>

// Purpose: keep one persistent headless MapLibre renderer inside each child process.
class ChildRenderer {
public:
    explicit ChildRenderer(const std::string& styleUrl);
    std::string renderTile(const TileJob& job);

private:
    struct Context;

    void recreateContext(const TileParams& params);

    TileParams defaultParams_;
    std::string styleUrl_;
    std::unique_ptr<Context> ctx_;
};

// Purpose: run the child-process render loop and stream PNG replies through pipes.
void childRenderLoop(int readFd, int writeFd, const std::string& styleUrl);
