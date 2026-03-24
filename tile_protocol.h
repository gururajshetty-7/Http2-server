#pragma once

#include <cstdint>
#include <string>

// Purpose: represent one tile request moving between server, threads, and child processes.
struct TileJob {
    uint64_t requestId = 0;
    int32_t z = 0;
    int32_t x = 0;
    int32_t y = 0;
};

// Purpose: carry one rendered tile reply back from a child process.
struct TileReply {
    uint64_t requestId = 0;
    int32_t status = 500;
    std::string payload;
    int64_t renderMs = 0;
};

// Purpose: keep the pipe request payload fixed-size and easy to read/write.
struct TileJobWire {
    uint64_t requestId = 0;
    int32_t z = 0;
    int32_t x = 0;
    int32_t y = 0;
};

// Purpose: prefix each pipe reply with status and payload length metadata.
struct TileReplyHeader {
    uint64_t requestId = 0;
    int32_t status = 500;
    uint32_t payloadSize = 0;
    int64_t renderMs = 0;
};
