cmake_minimum_required(VERSION 3.10)
project(Http2Project)

set(CMAKE_CXX_STANDARD 14)

find_package(Boost REQUIRED COMPONENTS system thread)

add_executable(server server.cpp)

target_link_libraries(server
    nghttp2_asio
    nghttp2
    Boost::system
    Boost::thread
    ssl
    crypto
)

