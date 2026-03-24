#include "process_pool.h"

#include "child_renderer.h"

#include <cerrno>
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <sys/wait.h>
#include <unistd.h>

namespace {

// Purpose: write the full byte sequence to the pipe without leaving partial messages behind.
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

// Purpose: read one framed reply completely so later requests do not see leftover bytes.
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

// Purpose: detect child failures that should quarantine that renderer from new work.
bool isFatalRenderMessage(const std::string& payload)
{
    return payload.find("Failed to load sprite") != std::string::npos ||
           payload.find("Stream error in the HTTP/2 framing layer") != std::string::npos ||
           payload.find("Error in the HTTP2 framing layer") != std::string::npos ||
           payload.find("loading style failed") != std::string::npos ||
           payload.find("SSL connect error") != std::string::npos ||
           payload.find("Failure when receiving data from the peer") != std::string::npos ||
           payload.find("Connection reset by peer") != std::string::npos;
}

}  // namespace

ProcessPool::ProcessPool(int count, const std::string& styleUrl)
    : styleUrl_(styleUrl)
{
    processes_.reserve(count);
    for (int i = 0; i < count; i++) {
        spawnChild(i);
    }
}

ProcessPool::~ProcessPool()
{
    for (auto& proc : processes_) {
        if (proc->writeFd >= 0) {
            TileJobWire shutdown{};
            (void)writeAll(proc->writeFd, &shutdown, sizeof(shutdown));
            close(proc->writeFd);
            proc->writeFd = -1;
        }
        if (proc->readFd >= 0) {
            close(proc->readFd);
            proc->readFd = -1;
        }
        if (proc->pid > 0) {
            int status = 0;
            waitpid(proc->pid, &status, 0);
        }
    }
}

TileReply ProcessPool::renderTile(const TileJob& job)
{
    RendererProcess& proc = pickProcess();
    return renderTileOnProcess(proc, job);
}

void ProcessPool::warmup()
{
    // Purpose: pre-load style and GPU state in every child before real traffic.
    std::cout << "[INIT] warming renderer children...\n";
    for (size_t i = 0; i < processes_.size(); ++i) {
        TileJob job;
        job.requestId = nextWarmupId_++;
        job.z = 10;
        job.x = 719;
        job.y = 455;

        TileReply reply = renderTileOnProcess(*processes_[i], job);
        std::cout << "[INIT] warmup child pid=" << processes_[i]->pid
                  << " status=" << reply.status
                  << " bytes=" << reply.payload.size() << "\n";
    }
}

RendererProcess& ProcessPool::pickProcess()
{
    size_t startIndex = nextProcessIndex_++ % processes_.size();
    size_t bestIndex = processes_.size();
    int minInflight = 0;

    for (size_t offset = 0; offset < processes_.size(); ++offset) {
        size_t index = (startIndex + offset) % processes_.size();
        if (!processes_[index]->healthy.load()) continue;
        int current = processes_[index]->inflight.load();
        if (bestIndex == processes_.size() || current < minInflight) {
            minInflight = current;
            bestIndex = index;
        }
    }

    if (bestIndex != processes_.size()) {
        return *processes_[bestIndex];
    }

    // Purpose: keep service alive by falling back only when every child is currently unhealthy.
    std::cerr << "[PARENT] warning: all renderer children marked unhealthy, reusing existing pool\n";
    bestIndex = startIndex;
    minInflight = processes_[bestIndex]->inflight.load();
    for (size_t offset = 1; offset < processes_.size(); ++offset) {
        size_t index = (startIndex + offset) % processes_.size();
        int current = processes_[index]->inflight.load();
        if (current < minInflight) {
            minInflight = current;
            bestIndex = index;
        }
    }
    return *processes_[bestIndex];
}

TileReply ProcessPool::renderTileOnProcess(RendererProcess& proc, const TileJob& job)
{
    proc.inflight++;
    std::lock_guard<std::mutex> lock(proc.ioMutex);
    // Purpose: measure parent-side pipe round trip for one child request.
    auto dispatchStart = std::chrono::steady_clock::now();

    TileJobWire wire;
    wire.requestId = job.requestId;
    wire.z = job.z;
    wire.x = job.x;
    wire.y = job.y;

    std::cout << "[PARENT] dispatch req=" << wire.requestId
              << " to child pid=" << proc.pid
              << " z/x/y=" << wire.z << "/" << wire.x << "/" << wire.y << "\n";

    TileReply reply;
    reply.requestId = wire.requestId;

    if (!writeAll(proc.writeFd, &wire, sizeof(wire))) {
        // Purpose: quarantine a child whose request pipe is no longer usable.
        proc.healthy = false;
        proc.inflight--;
        reply.status = 500;
        reply.payload = "Pipe write failed";
        std::cerr << "[PARENT] child pid=" << proc.pid
                  << " marked unhealthy after pipe write failure\n";
        return reply;
    }

    TileReplyHeader header;
    if (!readAll(proc.readFd, &header, sizeof(header))) {
        // Purpose: quarantine a child whose reply pipe is no longer usable.
        proc.healthy = false;
        proc.inflight--;
        reply.status = 500;
        reply.payload = "Pipe read failed";
        std::cerr << "[PARENT] child pid=" << proc.pid
                  << " marked unhealthy after pipe header read failure\n";
        return reply;
    }

    reply.requestId = header.requestId;
    reply.status = header.status;
    reply.renderMs = header.renderMs;
    reply.payload.resize(header.payloadSize);
    if (header.payloadSize > 0 &&
        !readAll(proc.readFd, reply.payload.data(), header.payloadSize)) {
        // Purpose: quarantine a child whose payload stream became desynchronized.
        proc.healthy = false;
        proc.inflight--;
        reply.status = 500;
        reply.payload = "Pipe payload read failed";
        std::cerr << "[PARENT] child pid=" << proc.pid
                  << " marked unhealthy after pipe payload read failure\n";
        return reply;
    }

    if (isFatalChildFailure(reply)) {
        // Purpose: stop dispatching into a child that entered a repeated fatal render-error loop.
        proc.healthy = false;
        std::cerr << "[PARENT] child pid=" << proc.pid
                  << " marked unhealthy after fatal render failure\n";
    }

    proc.inflight--;
    auto roundTripMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - dispatchStart).count();
    std::cout << "[PARENT] reply req=" << reply.requestId
              << " from child pid=" << proc.pid
              << " bytes=" << reply.payload.size()
              << " child_render_ms=" << reply.renderMs
              << " round_trip_ms=" << roundTripMs << "\n";
    return reply;
}

bool ProcessPool::isFatalChildFailure(const TileReply& reply) const
{
    if (reply.status == 200) return false;
    return isFatalRenderMessage(reply.payload);
}

void ProcessPool::spawnChild(int index)
{
    int parentToChild[2];
    int childToParent[2];
    if (pipe(parentToChild) != 0 || pipe(childToParent) != 0) {
        throw std::runtime_error("pipe() failed");
    }

    pid_t pid = fork();
    if (pid < 0) {
        close(parentToChild[0]);
        close(parentToChild[1]);
        close(childToParent[0]);
        close(childToParent[1]);
        throw std::runtime_error("fork() failed");
    }

    if (pid == 0) {
        close(parentToChild[1]);
        close(childToParent[0]);
        childRenderLoop(parentToChild[0], childToParent[1], styleUrl_);
    }

    close(parentToChild[0]);
    close(childToParent[1]);

    auto proc = std::make_unique<RendererProcess>();
    proc->pid = pid;
    proc->writeFd = parentToChild[1];
    proc->readFd = childToParent[0];
    processes_.push_back(std::move(proc));

    std::cout << "[INIT] spawned renderer child " << index
              << " pid=" << pid << "\n";
}
