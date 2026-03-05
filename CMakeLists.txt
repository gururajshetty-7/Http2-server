# cmake_minimum_required(VERSION 3.19)
# project(Http2Project)

# add_compile_options(-Wno-unused-parameter)

# # set(CMAKE_CXX_STANDARD 14)
# set(CMAKE_CXX_STANDARD 17)

# find_package(Boost REQUIRED COMPONENTS system thread)
# add_subdirectory(3rdparty/maplibre-native)
# # include(3rdparty/maplibre-native/platform/linux/linux.cmake)

# add_executable(server 
#       server.cpp 
# )

# target_link_libraries(server
#     PRIVATE
#     nghttp2_asio
#     nghttp2
#     Boost::system
#     Boost::thread
#     ssl
#     crypto
# )

# target_link_libraries(
#     server
#     PRIVATE Mapbox::Base::Extras::args mbgl-compiler-options mbgl-core
# )

# if(WIN32)
#     find_package(libuv REQUIRED)

#     target_link_libraries(
#         server PRIVATE $<IF:$<TARGET_EXISTS:libuv::uv_a>,libuv::uv_a,libuv::uv>
#     )
# endif()


# cmake_minimum_required(VERSION 3.19)
# project(Http2Project)

# set(CMAKE_CXX_STANDARD 17)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)
# add_compile_options(-Wno-unused-parameter)

# find_package(CURL REQUIRED)
# # find_package(ICU OPTIONAL_COMPONENTS i18n)
# # find_package(ICU OPTIONAL_COMPONENTS uc)
# find_package(ICU 70 REQUIRED COMPONENTS uc i18n)
# set(MLN_USE_BUILTIN_ICU FALSE)  
# find_package(JPEG REQUIRED)
# find_package(PNG REQUIRED)
# find_package(PkgConfig REQUIRED)
# if (MLN_WITH_X11)
#     find_package(X11 REQUIRED)
# endif ()
# find_package(Threads REQUIRED)
# find_package(Boost REQUIRED COMPONENTS system thread)


# # Correct MapLibre flags
# set(MLN_ENABLE_TESTS OFF)
# set(MLN_ENABLE_BENCHMARK OFF)
# set(MLN_ENABLE_TOOLS OFF)

# # You MUST enable rendering (headless requires renderer)
# set(MLN_WITH_CORE_ONLY OFF)
# set(MLN_ENABLE_RENDERING ON)

# link_libraries(
#     /usr/lib/x86_64-linux-gnu/libicuuc.so.70
#     /usr/lib/x86_64-linux-gnu/libicui18n.so.70
#     /usr/lib/x86_64-linux-gnu/libicudata.so.70
# )

# add_subdirectory(3rdparty/maplibre-native)


# pkg_search_module(WEBP libwebp REQUIRED)
# pkg_search_module(LIBUV libuv REQUIRED)

# target_sources(
#     mbgl-core
#     PRIVATE
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/gfx/headless_backend.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/gfx/headless_frontend.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/gl/headless_backend.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/i18n/collator.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/i18n/number_format.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/layermanager/layer_manager.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/platform/time.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/asset_file_source.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/database_file_source.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/file_source_manager.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/file_source_request.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/http_file_source.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/local_file_request.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/local_file_source.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/mbtiles_file_source.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/main_resource_loader.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/offline.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/offline_database.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/offline_download.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/online_file_source.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/sqlite3.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/text/bidi.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/text/local_glyph_rasterizer.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/async_task.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/compression.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/image.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/jpeg_reader.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/webp_reader.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/logging_stderr.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/monotonic_timer.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/png_reader.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/png_writer.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/run_loop.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/string_stdlib.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/thread.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/thread_local.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/timer.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/utf.cpp
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/linux/src/gl_functions.cpp
# )

# if(MLN_WITH_EGL)
#     find_package(OpenGL REQUIRED EGL)
#     target_sources(
#         mbgl-core
#         PRIVATE
#             ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/linux/src/headless_backend_egl.cpp
#     )
#     target_link_libraries(
#         mbgl-core
#         PRIVATE
#             OpenGL::EGL
#     )
#     if (MLN_WITH_WAYLAND)
#         target_compile_definitions(mbgl-core PUBLIC
#                 EGL_NO_X11
#                 MESA_EGL_NO_X11_HEADERS
#                 WL_EGL_PLATFORM
#         )
#     endif()
# else()
#     find_package(OpenGL REQUIRED GLX)
#     target_sources(
#         mbgl-core
#         PRIVATE
#             ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/linux/src/headless_backend_glx.cpp
#     )
#     target_link_libraries(
#         mbgl-core
#         PRIVATE
#             OpenGL::GLX
#     )
# endif()

# target_include_directories(
#     mbgl-core
#     PUBLIC ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/include
#     PRIVATE
#         ${CURL_INCLUDE_DIRS}
#         ${JPEG_INCLUDE_DIRS}
#         ${LIBUV_INCLUDE_DIRS}
#         ${X11_INCLUDE_DIRS}
#         ${WEBP_INCLUDE_DIRS}
# )

# include(${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/vendor/nunicode.cmake)
# include(${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/vendor/sqlite.cmake)

# if(NOT ${ICU_FOUND} OR "${ICU_VERSION}" VERSION_LESS 62.0)
#     message(STATUS "ICU not found or too old, using builtin.")

#     set(MLN_USE_BUILTIN_ICU TRUE)
#     include(${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/vendor/icu.cmake)

#     set_source_files_properties(
#         ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/i18n/number_format.cpp
#         PROPERTIES
#         COMPILE_DEFINITIONS
#         MBGL_USE_BUILTIN_ICU
#     )
# endif()

# target_link_libraries(
#     mbgl-core
#     PRIVATE
#         ${CURL_LIBRARIES}
#         ${JPEG_LIBRARIES}
#         ${LIBUV_LIBRARIES}
#         ${X11_LIBRARIES}
#         ${CMAKE_THREAD_LIBS_INIT}
#         ${WEBP_LIBRARIES}
#         # $<$<NOT:$<BOOL:${MLN_USE_BUILTIN_ICU}>>:ICU::i18n>
#         # $<$<NOT:$<BOOL:${MLN_USE_BUILTIN_ICU}>>:ICU::uc>
#         # $<$<BOOL:${MLN_USE_BUILTIN_ICU}>:mbgl-vendor-icu>
#         PNG::PNG
#         mbgl-vendor-nunicode
#         mbgl-vendor-sqlite
#     PUBLIC
#         $<$<NOT:$<BOOL:${MLN_USE_BUILTIN_ICU}>>:ICU::i18n>
#         $<$<NOT:$<BOOL:${MLN_USE_BUILTIN_ICU}>>:ICU::uc>
#         $<$<BOOL:${MLN_USE_BUILTIN_ICU}>:mbgl-vendor-icu>
# )


# add_executable(server server.cpp)

# target_link_libraries(server
#     PRIVATE
#         nghttp2_asio
#         nghttp2
#         mbgl-core
#         mbgl-compiler-options
#         Mapbox::Base::Extras::args
#         Boost::system
#         Boost::thread
#         ssl
#         crypto
        
# )


cmake_minimum_required(VERSION 3.19)
project(Http2Project)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wno-unused-parameter)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# -------------------------------------------------------
#  DEPENDENCIES
# -------------------------------------------------------
find_package(CURL     REQUIRED)
find_package(ICU 70   REQUIRED COMPONENTS uc i18n)
find_package(JPEG     REQUIRED)
find_package(PNG      REQUIRED)
find_package(PkgConfig REQUIRED)
find_package(Threads  REQUIRED)
find_package(Boost    REQUIRED COMPONENTS system thread)

# -------------------------------------------------------
#  EGL: enable offscreen rendering
#  Reason: EGL supports multiple independent offscreen
#          OpenGL contexts on the same GPU — no X11 display
#          needed, safe for multi-threaded headless rendering
# -------------------------------------------------------
set(MLN_WITH_EGL ON)

# -------------------------------------------------------
#  ICU FIX 1: force system ICU, never use builtin
#  Reason: builtin ICU is incomplete — missing icu_70::
#          symbols that bidi.cpp and number_format.cpp need
# -------------------------------------------------------
set(MLN_USE_BUILTIN_ICU FALSE)

# -------------------------------------------------------
#  ICU FIX 2: inject ICU globally before add_subdirectory
#  Reason: maplibre's internal binaries also need ICU but
#          we can't modify their CMakeLists — this covers them
# -------------------------------------------------------
link_libraries(
    /usr/lib/x86_64-linux-gnu/libicuuc.so.70
    /usr/lib/x86_64-linux-gnu/libicui18n.so.70
    /usr/lib/x86_64-linux-gnu/libicudata.so.70
)

# -------------------------------------------------------
#  MAPLIBRE FLAGS
# -------------------------------------------------------
set(MLN_ENABLE_TESTS      OFF)
set(MLN_ENABLE_BENCHMARK  OFF)
set(MLN_ENABLE_TOOLS      OFF)
set(MLN_WITH_CORE_ONLY    OFF)
set(MLN_ENABLE_RENDERING  ON)

add_subdirectory(3rdparty/maplibre-native)

# -------------------------------------------------------
#  PLATFORM LIBS
# -------------------------------------------------------
pkg_search_module(WEBP  libwebp REQUIRED)
pkg_search_module(LIBUV libuv   REQUIRED)

# -------------------------------------------------------
#  MAPLIBRE PLATFORM SOURCES
#  Reason: MapLibre doesn't compile platform code by default
# -------------------------------------------------------
target_sources(mbgl-core PRIVATE
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/gfx/headless_backend.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/gfx/headless_frontend.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/gl/headless_backend.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/i18n/collator.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/i18n/number_format.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/layermanager/layer_manager.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/platform/time.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/asset_file_source.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/database_file_source.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/file_source_manager.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/file_source_request.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/http_file_source.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/local_file_request.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/local_file_source.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/mbtiles_file_source.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/main_resource_loader.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/offline.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/offline_database.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/offline_download.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/online_file_source.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/storage/sqlite3.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/text/bidi.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/text/local_glyph_rasterizer.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/async_task.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/compression.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/image.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/jpeg_reader.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/webp_reader.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/logging_stderr.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/monotonic_timer.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/png_reader.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/png_writer.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/run_loop.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/string_stdlib.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/thread.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/thread_local.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/timer.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/src/mbgl/util/utf.cpp
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/linux/src/gl_functions.cpp
)

# -------------------------------------------------------
#  EGL BACKEND
#  Reason: EGL is offscreen — each thread gets its own
#          EGL context, no X11 display needed, no sharing
# -------------------------------------------------------
find_package(OpenGL REQUIRED EGL)
target_sources(mbgl-core PRIVATE
    ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/linux/src/headless_backend_egl.cpp
)
target_link_libraries(mbgl-core PRIVATE OpenGL::EGL)

# -------------------------------------------------------
#  MBGL-CORE INCLUDE DIRS
# -------------------------------------------------------
target_include_directories(mbgl-core
    PUBLIC  ${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/platform/default/include
    PRIVATE
        ${CURL_INCLUDE_DIRS}
        ${JPEG_INCLUDE_DIRS}
        ${LIBUV_INCLUDE_DIRS}
        ${WEBP_INCLUDE_DIRS}
)

# -------------------------------------------------------
#  VENDOR LIBS
# -------------------------------------------------------
include(${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/vendor/nunicode.cmake)
include(${PROJECT_SOURCE_DIR}/3rdparty/maplibre-native/vendor/sqlite.cmake)

# -------------------------------------------------------
#  MBGL-CORE LINK LIBRARIES
#  ICU is PUBLIC so it propagates to anything linking mbgl-core
# -------------------------------------------------------
target_link_libraries(mbgl-core
    PRIVATE
        ${CURL_LIBRARIES}
        ${JPEG_LIBRARIES}
        ${LIBUV_LIBRARIES}
        ${CMAKE_THREAD_LIBS_INIT}
        ${WEBP_LIBRARIES}
        JPEG::JPEG
        PNG::PNG
        mbgl-vendor-nunicode
        mbgl-vendor-sqlite
    PUBLIC
        ICU::uc
        ICU::i18n
)

# -------------------------------------------------------
#  SERVER EXECUTABLE
# -------------------------------------------------------
add_executable(server server.cpp)

target_link_libraries(server
    PRIVATE
        nghttp2_asio
        nghttp2
        jpeg
        mbgl-core
        mbgl-compiler-options
        Mapbox::Base::Extras::args
        Boost::system
        Boost::thread
        ssl
        crypto
)


