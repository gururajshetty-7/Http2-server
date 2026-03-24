#pragma once

#include "tile_protocol.h"

#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <sys/types.h>
#include <vector>

// Purpose: keep one child-process connection and its IPC state together.
struct RendererProcess {
    pid_t pid = -1;
    int writeFd = -1;
    int readFd = -1;
    std::atomic<int> inflight{0};
    // Purpose: stop routing new work into a child that entered a fatal render failure loop.
    std::atomic<bool> healthy{true};
    std::mutex ioMutex;
};

// Purpose: own renderer child processes and route tile jobs to them.
class ProcessPool {
public:
    ProcessPool(int count, const std::string& styleUrl);
    ~ProcessPool();

    TileReply renderTile(const TileJob& job);
    void warmup();

private:
    RendererProcess& pickProcess();
    TileReply renderTileOnProcess(RendererProcess& proc, const TileJob& job);
    bool isFatalChildFailure(const TileReply& reply) const;
    void spawnChild(int index);

    std::vector<std::unique_ptr<RendererProcess>> processes_;
    std::string styleUrl_;
    std::atomic<size_t> nextProcessIndex_{0};
    uint64_t nextWarmupId_ = 1000000;
};
