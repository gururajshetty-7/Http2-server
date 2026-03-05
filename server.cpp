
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
// #include <atomic>
// #include <thread>
// #include <chrono>
// #include <cmath>
// #include <mutex>

// using namespace nghttp2::asio_http2;
// using namespace nghttp2::asio_http2::server;
// using namespace mbgl;

// struct TileParams {
//     uint32_t width      = 512;
//     uint32_t height     = 512;
//     double   lat        = 37.7749;
//     double   lon        = -122.4194;
//     double   zoom       = 12;
//     double   bearing    = 0;
//     double   pitch      = 0;
//     double   pixelRatio = 1.0;
// };

// class BlockingObserver : public mbgl::MapObserver {
// public:
//     std::atomic<bool> finished{false};
//     void reset() { finished = false; }
//     void onDidFinishRenderingFrame(RenderFrameStatus) override {
//         finished = true;
//     }
// };

// struct MapContext {
//     util::RunLoop    loop;
//     HeadlessFrontend frontend;
//     BlockingObserver obs;
//     Map              map;

//     MapContext(const TileParams& p)
//         : frontend({p.width, p.height}, p.pixelRatio)
//         , map(frontend, obs,
//               MapOptions()
//                   .withMapMode(MapMode::Static)
//                   .withSize(frontend.getSize())
//                   .withPixelRatio(p.pixelRatio),
//               ResourceOptions().withApiKey(""))
//     {}
// };

// // ---------------- GLOBAL PERSISTENT CONTEXT ------------------
// static std::unique_ptr<MapContext> GLOBAL_CTX;
// static bool GLOBAL_STYLE_LOADED = false;
// static std::mutex GLOBAL_RENDER_LOCK;
// // -------------------------------------------------------------

// void tileToLatLon(int x, int y, int z, double& lat, double& lon)
// {
//     int n = 1 << z;
//     lon   = (x + 0.5) / n * 360.0 - 180.0;
//     double lat_rad = std::atan(std::sinh(M_PI * (1.0 - 2.0 * (y + 0.5) / n)));
//     lat = lat_rad * 180.0 / M_PI;
// }

// std::string getQueryParam(const std::string& query,
//                           const std::string& key,
//                           const std::string& def)
// {
//     size_t pos = query.find(key + "=");
//     if (pos == std::string::npos) return def;

//     size_t start = pos + key.size() + 1;
//     if (key == "style") {
//         return query.substr(start);
//     }

//     size_t end = query.find("&", start);
//     return query.substr(start, end - start);
// }

// TileParams parseQueryParams(const std::string& query)
// {
//     TileParams p;
//     p.width   = std::stoi(getQueryParam(query, "width",   "512"));
//     p.height  = std::stoi(getQueryParam(query, "height",  "512"));
//     p.bearing = std::stod(getQueryParam(query, "bearing", "0"));
//     p.pitch   = std::stod(getQueryParam(query, "pitch",   "0"));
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
//         bool hasQuery = (url.find("?") != std::string::npos);
//         url += (hasQuery ? "&" : "?");
//         url += "t=" + std::to_string(std::time(nullptr));
//     }

//     std::cout << "DEBUG: Final style_url = " << url << std::endl;
//     return url;
// }

// std::string renderTile(HeadlessFrontend& frontend, Map& map)
// {
//     PremultipliedImage img = frontend.render(map).image;
//     std::string pngData = encodePNG(img);
//     return pngData;
// }

// void sendPng(const response& res, const std::string& pngData)
// {
//     nghttp2::asio_http2::header_map headers;
//     headers.emplace("content-type",   nghttp2::asio_http2::header_value{"image/png", false});
//     headers.emplace("content-length", nghttp2::asio_http2::header_value{std::to_string(pngData.size()), false});
//     res.write_head(200, headers);
//     res.end(pngData);
// }

// int main() {
//     boost::system::error_code ec;

//     // TLS
//     boost::asio::ssl::context tls_ctx(boost::asio::ssl::context::tlsv12);
//     tls_ctx.use_certificate_file("../server.crt", boost::asio::ssl::context::pem);
//     tls_ctx.use_private_key_file("../server.key",  boost::asio::ssl::context::pem);

// #if (OPENSSL_VERSION_NUMBER >= 0x10002000L)
//     SSL_CTX_set_alpn_select_cb(
//         tls_ctx.native_handle(),
//         [](SSL*, const unsigned char** out, unsigned char* outlen,
//            const unsigned char* in, unsigned int inlen, void*) -> int {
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

//     std::string style_url = normalizeStyleUrl(
//         "https://localhost:8080/style/style.json?colour=DAY&point=PAPER_CHART&line=LINES&polygon=SYMBOLIZED_BOUNDARIES&no-global-state=true"
//     );

//     http2 server;
//     boost::asio::io_context ioc;

//     // Keep io_context alive even when there's no pending work
//     auto work_guard = boost::asio::make_work_guard(ioc);

//     // Run io_context on a separate thread
//     std::thread io_thread([&ioc]() {
//         ioc.run();
//     });

//     server.handle("/", [](const request&, const response& res) {
//         res.write_head(200);
//         res.end("Root OK\n");
//     });

//     server.handle("/test", [](const request&, const response& res) {
//         res.write_head(200);
//         res.end("Test OK\n");
//     });

//     server.handle("/get_tile/", [&](const request& req, const response& res)
//     {
//         // std::cout<<"inside get_tile handler1,"<<std::endl;

//         // sleep(5);
//         // res.write_head(200);
//         // res.end("Hello after 5 seconds!\n");

//         // auto& io = res.io_service();
//         // // auto res_ptr = std::make_shared<const response*>(&res); // <-- Create shared_ptr to response

//             // Create a timer associated with io_service
//         // auto timer = std::make_shared<boost::asio::steady_timer>(ioc);

//         // // Set timer for 5 seconds
//         // timer->expires_after(std::chrono::seconds(5));
//         // std::cout<<"inside get_tile handler2,"<<std::endl;

//         // // Asynchronous wait
//         // timer->async_wait([&res, timer](const boost::system::error_code &timer_ec) {
//         //     std::cout<<"inside get_tile handler3,"<<std::endl;

//         //     if (!timer_ec) {
//         //         res.write_head(200);
//         //         res.end("Hello after 5 seconds!\n");
//         //     }
//         // });

//         // std::cout<<"inside get_tile handler4,"<<std::endl;

//         try {
//             std::lock_guard<std::mutex> lock(GLOBAL_RENDER_LOCK);

//             std::string path  = req.uri().path;
//             std::string query = req.uri().raw_query;
//             TileParams  p     = parseQueryParams(query);
//             std::string final_style = style_url;

//             int z, x, y;
//             if (sscanf(path.c_str(), "/get_tile/%d/%d/%d", &z, &x, &y) == 3) {
//                 double lat, lon;
//                 tileToLatLon(x, y, z, lat, lon);
//                 p.lat  = lat;
//                 p.lon  = lon;
//                 p.zoom = z;
//             } else {
//                 std::string style_path = getQueryParam(query, "style", "");
//                 if (style_path.empty()) {
//                     res.write_head(400);
//                     res.end("Bad Request");
//                     return;
//                 }
//                 final_style = normalizeStyleUrl(style_path);
//             }

//             // ---------- GLOBAL CONTEXT INITIALIZE ONCE ----------
//             if (!GLOBAL_CTX) {
//                 GLOBAL_CTX = std::make_unique<MapContext>(p);
//             }

//             if (!GLOBAL_STYLE_LOADED) {
//                 GLOBAL_CTX->map.getStyle().loadURL(final_style);
//                 GLOBAL_STYLE_LOADED = true;
//             }
//             // -----------------------------------------------------

//             GLOBAL_CTX->map.jumpTo(CameraOptions()
//                 .withCenter(LatLng{p.lat, p.lon})
//                 .withZoom(p.zoom)
//                 .withBearing(p.bearing)
//                 .withPitch(p.pitch));

            
//             std::string png = renderTile(GLOBAL_CTX->frontend, GLOBAL_CTX->map);

//             // std::cout<<"inside get_tile handler2,"<<std::endl;
//             sendPng(res, png);
//             // std::cout<<"inside get_tile handler3,"<<std::endl;

//         }
//         catch (std::exception& e) {
//             std::cout << "ERROR: " << e.what() << std::endl;
//             res.write_head(500);
//             res.end(std::string("Error: ") + e.what());
//         }
//     });

//     std::cout << "HTTPS HTTP/2 running at https://localhost:3443\n";

//     // boost::asio::io_context io;

//     if (server.listen_and_serve(ec, tls_ctx, "0.0.0.0", "3443")) {
//         std::cerr << "Error: " << ec.message() << std::endl;
//     }


//     std::cout << "HTTPS HTTP/2 ran at https://localhost:3443\n";

//     // io.run();

//     return 0;
// }


#include <iostream>
#include <nghttp2/asio_http2_server.h>
#include <boost/asio/ssl/context.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/post.hpp>
#include <openssl/ssl.h>

#include <mbgl/map/map.hpp>
#include <mbgl/map/map_options.hpp>
#include <mbgl/util/image.hpp>
#include <mbgl/util/run_loop.hpp>
#include <mbgl/gfx/headless_frontend.hpp>
#include <mbgl/style/style.hpp>

#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <functional>
#include <future>
#include <list>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <atomic>
#include <algorithm>

using namespace nghttp2::asio_http2;
using namespace nghttp2::asio_http2::server;
using namespace mbgl;


static constexpr int WORKER_COUNT   = 2;    // parallel render workers (safe EGL default)
static constexpr int CACHE_MAX_SIZE = 512;  // tiles kept in memory

struct TileParams {
    uint32_t width      = 512;
    uint32_t height     = 512;
    double   lat        = 0.0;
    double   lon        = 0.0;
    double   zoom       = 12.0;
    double   bearing    = 0.0;
    double   pitch      = 0.0;
    double   pixelRatio = 1.0;
};

class RenderObserver : public mbgl::MapObserver {
public:
    void onDidFinishRenderingFrame(RenderFrameStatus) override {}
};

// ============================================================
//  LRU CACHE
//  Purpose: stores recently rendered tile PNGs in memory.
//           All workers share this cache.
//           Thread-safe via internal mutex.
// ============================================================
class TileCache {
public:
    explicit TileCache(size_t maxSize) : maxSize_(maxSize) {}

    // Purpose: look up tile by key. Returns "" if not found.
    std::string get(const std::string& key)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it == map_.end()) return "";
        lru_.splice(lru_.begin(), lru_, it->second);
        return it->second->second;
    }

    // Purpose: store rendered tile. Evicts oldest entry if full.
    void put(const std::string& key, const std::string& value)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second->second = value;
            lru_.splice(lru_.begin(), lru_, it->second);
            return;
        }
        lru_.push_front({key, value});
        map_[key] = lru_.begin();
        if (lru_.size() > maxSize_) {
            map_.erase(lru_.back().first);
            lru_.pop_back();
        }
    }

private:
    size_t                                                       maxSize_;
    std::mutex                                                   mutex_;
    std::list<std::pair<std::string, std::string>>               lru_;
    std::unordered_map<std::string,
        std::list<std::pair<std::string,std::string>>::iterator> map_;
};

// ============================================================
//  RENDER WORKER
//  Purpose: one self-contained render unit.
//           Each worker owns:
//             - its own thread
//             - its own MapContext (created ON its own thread)
//             - its own task queue
// ============================================================
class RenderWorker {
public:
    using Task = std::function<void()>;

    explicit RenderWorker(int id) : id_(id), running_(true) {
        // Purpose: start the worker thread. The thread will create MapContext and run the workerLoop function.
        thread_ = std::thread(&RenderWorker::workerLoop, this);
    }

    ~RenderWorker() {
        // Purpose: signal thread to stop and wait for it to finish
        {
            std::lock_guard<std::mutex> lock(mutex_);
            running_ = false;
        }
        cv_.notify_one();
        if (thread_.joinable()) thread_.join();
    }

    // Purpose: add a render task to this worker's queue
    void post(Task task) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(std::move(task));
        }
        cv_.notify_one();
    }

    // Purpose: how many tasks are waiting in this worker's queue
    size_t queueSize() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }

private:
    // Purpose: the actual thread function.
    //          Creates MapContext here (thread-local OpenGL context)
    //          then loops forever processing tasks.
    void workerLoop()
    {
        std::cout << "[WORKER " << id_ << "] started, creating MapContext\n";

        // MapContext created ON THIS THREAD — OpenGL context is
        // bound here and never leaves this thread
        try {
            TileParams defaultParams;
            ctx_ = std::make_unique<MapContext>(defaultParams);
            std::cout << "[WORKER " << id_ << "] MapContext ready\n";
        } catch (const std::exception& e) {
            std::cerr << "[WORKER " << id_ << "] MapContext init failed: "
                      << e.what() << "\n";
            return;
        } catch (...) {
            std::cerr << "[WORKER " << id_ << "] MapContext init failed: unknown error\n";
            return;
        }

        while (true) {
            Task task;
            {
                std::unique_lock<std::mutex> lock(mutex_);
                // wait until there's a task or we're shutting down
                cv_.wait(lock, [this] {
                    return !queue_.empty() || !running_;
                });

                if (!running_ && queue_.empty()) break;

                task = std::move(queue_.front());
                queue_.pop();
            }

            // run the task — render happens here, on this thread
            try {
                task();
            }
            catch (const std::exception& e) {
                std::cerr << "[WORKER " << id_ << "] task error: "
                          << e.what() << "\n";
            }
            catch (...) {
                std::cerr << "[WORKER " << id_ << "] unknown task error\n";
            }
        }

        std::cout << "[WORKER " << id_ << "] stopped\n";
    }

    struct MapContext {
        util::RunLoop    loop;
        HeadlessFrontend frontend;
        RenderObserver   observer;
        Map              map;
        bool             styleLoaded = false;
        uint32_t         width = 0;
        uint32_t         height = 0;
        double           pixelRatio = 1.0;

        explicit MapContext(const TileParams& p)
            : frontend({p.width, p.height}, p.pixelRatio)
            , map(frontend, observer,
                  MapOptions()
                      .withMapMode(MapMode::Static)
                      .withSize(frontend.getSize())
                      .withPixelRatio(p.pixelRatio),
                  ResourceOptions().withApiKey(""))
            , width(p.width)
            , height(p.height)
            , pixelRatio(p.pixelRatio)
        {}
    };

public:
    // Purpose: render a tile using THIS worker's MapContext.
    //          Called from inside a task posted to this worker.
    std::string render(const TileParams& p, const std::string& styleUrl)
    {
        // Recreate thread-local map context if tile dimensions or pixel ratio changed.
        // HeadlessFrontend/Map are size-bound at creation time.
        if (!ctx_ ||
            ctx_->width != p.width ||
            ctx_->height != p.height ||
            std::abs(ctx_->pixelRatio - p.pixelRatio) > 1e-9) {
            ctx_ = std::make_unique<MapContext>(p);
        }

        if (!ctx_->styleLoaded) {
            ctx_->map.getStyle().loadURL(styleUrl);
            ctx_->styleLoaded = true;
        }

        ctx_->map.jumpTo(
            CameraOptions()
                .withCenter(LatLng{p.lat, p.lon})
                .withZoom(p.zoom)
                .withBearing(p.bearing)
                .withPitch(p.pitch));

        PremultipliedImage img = ctx_->frontend.render(ctx_->map).image;
        return encodePNG(img);
    }

private:
    int                         id_;
    std::thread                 thread_;
    std::unique_ptr<MapContext> ctx_;
    std::queue<Task>            queue_;
    mutable std::mutex          mutex_;
    std::condition_variable     cv_;
    bool                        running_;
};

// ============================================================
//  WORKER POOL
//  Purpose: manages all workers and routes incoming tasks
//           to the least busy worker (load balancing).
// ============================================================
class WorkerPool {
public:
    explicit WorkerPool(int count) {
        for (int i = 0; i < count; i++) {
            workers_.push_back(std::make_unique<RenderWorker>(i));
        }
    }

    // Purpose: pick the worker with the smallest queue and post
    //          the task to it — automatic load balancing
    using PoolTask = std::function<void(RenderWorker&)>;

    void post(PoolTask task) {
        // find least busy worker
        RenderWorker* best = workers_[0].get();
        size_t        minQ = best->queueSize();

        for (auto& w : workers_) {
            size_t q = w->queueSize();
            if (q < minQ) {
                minQ = q;
                best = w.get();
            }
        }

        // wrap task so worker passes itself in when executing
        RenderWorker* chosen = best;
        best->post([chosen, t = std::move(task)]() {
            t(*chosen);
        });
    }

private:
    std::vector<std::unique_ptr<RenderWorker>> workers_;
};

static TileCache  TILE_CACHE(CACHE_MAX_SIZE);
static WorkerPool* POOL = nullptr;  // initialized in main

void tileToLatLon(int x, int y, int z, double& lat, double& lon)
{
    int    n      = 1 << z;
    lon            = (x + 0.5) / n * 360.0 - 180.0;
    double lat_rad = std::atan(std::sinh(M_PI * (1.0 - 2.0 * (y + 0.5) / n)));
    lat            = lat_rad * 180.0 / M_PI;
}

// ============================================================
//  HELPER: getQueryParam
//  Purpose: extract one value from a URL query string
// ============================================================
std::string getQueryParam(const std::string& query,
                          const std::string& key,
                          const std::string& defaultVal)
{
    size_t pos = query.find(key + "=");
    if (pos == std::string::npos) return defaultVal;
    size_t start = pos + key.size() + 1;
    size_t end   = query.find("&", start);
    return query.substr(start, end - start);
}

// ============================================================
//  HELPER: parseQueryParams
//  Purpose: parse URL query string into TileParams.
//           Safe fallbacks prevent crashes on bad input.
// ============================================================
TileParams parseQueryParams(const std::string& query)
{
    TileParams p;
    auto safeInt = [&](const std::string& k, int def) -> int {
        try { return std::stoi(getQueryParam(query, k, std::to_string(def))); }
        catch (...) { return def; }
    };
    auto safeDbl = [&](const std::string& k, double def) -> double {
        try { return std::stod(getQueryParam(query, k, std::to_string(def))); }
        catch (...) { return def; }
    };
    p.width   = static_cast<uint32_t>(safeInt("width",   512));
    p.height  = static_cast<uint32_t>(safeInt("height",  512));
    p.bearing = safeDbl("bearing", 0.0);
    p.pitch   = safeDbl("pitch",   0.0);
    p.pixelRatio = safeDbl("pixelRatio", 1.0);

    // Bound expensive render inputs to keep latency predictable.
    p.width = std::clamp<uint32_t>(p.width, 64, 1024);
    p.height = std::clamp<uint32_t>(p.height, 64, 1024);
    p.pixelRatio = std::clamp(p.pixelRatio, 0.5, 4.0);
    return p;
}

// ============================================================
//  HELPER: normalizeStyleUrl
//  Purpose: ensure style URL is valid, add file:// if local path
// ============================================================
std::string normalizeStyleUrl(const std::string& raw)
{
    std::string url = raw;
    if (url.find("://") == std::string::npos) {
        if (url[0] != '/') {
            char cwd[1024];
            if (getcwd(cwd, sizeof(cwd)) != nullptr) {
                url = std::string(cwd) + "/" + url;
            }
        }
        url = "file://" + url;
    }
    return url;
}

// ============================================================
//  HELPER: makeTileKey
//  Purpose: unique cache key for a tile.
//           Same tile + params = same key = cache hit.
// ============================================================
std::string makeTileKey(int z, int x, int y, const TileParams& p)
{
    return std::to_string(z) + "/" +
           std::to_string(x) + "/" +
           std::to_string(y) +
           "?w=" + std::to_string(p.width) +
           "&h=" + std::to_string(p.height) +
           "&r=" + std::to_string(p.pixelRatio) +
           "&b=" + std::to_string(p.bearing) +
           "&p=" + std::to_string(p.pitch);
}

// void sendPng(const response& res, const std::string& pngData)
// {
//     header_map headers;
//     headers.emplace("content-type",
//         header_value{"image/png", false});
//     headers.emplace("content-length",
//         header_value{std::to_string(pngData.size()), false});
//     headers.emplace("cache-control",
//         header_value{"public, max-age=3600", false});
//     res.write_head(200, headers);
//     res.end(pngData);
// }

// void sendError(const response& res, int code, const std::string& msg)
// {
//     res.write_head(code);
//     res.end(msg);
// }

void sendPng(const response& res, const std::string& pngData)
{
    header_map headers;
    headers.emplace("content-type",
        header_value{"image/png", false});
    headers.emplace("content-length",
        header_value{std::to_string(pngData.size()), false});
    headers.emplace("cache-control",
        header_value{"public, max-age=3600", false});
    headers.emplace("access-control-allow-origin",
        header_value{"*", false});
    res.write_head(200, headers);
    res.end(pngData);
}

void sendError(const response& res, int code, const std::string& msg)
{
    header_map headers;
    headers.emplace("access-control-allow-origin",
        header_value{"*", false});
    res.write_head(code, headers);
    res.end(msg);
}

struct RenderResult {
    int         code = 200;
    std::string body;
    bool        isPng = false;
};

// ============================================================
//  CORE: handleTileRequest
//  Purpose: full pipeline for one tile request.
//           Runs INSIDE a worker thread (not nghttp2's thread).
//           Steps: parse → cache → render → cache store → respond
// ============================================================
RenderResult handleTileRequest(RenderWorker&      worker,
                               const std::string& path,
                               const std::string& query,
                               const std::string& styleUrl)
{
    try {
        TileParams p = parseQueryParams(query);

        int z = 0, x = 0, y = 0;
        if (sscanf(path.c_str(), "/get_tile/%d/%d/%d", &z, &x, &y) != 3) {
            return {400, "Bad Request: path must be /get_tile/z/x/y", false};
        }

        double lat, lon;
        tileToLatLon(x, y, z, lat, lon);
        p.lat  = lat;
        p.lon  = lon;
        p.zoom = z;

        std::string key = makeTileKey(z, x, y, p);

        // --- cache check ---
        std::string cached = TILE_CACHE.get(key);
        if (!cached.empty()) {
            return {200, std::move(cached), true};
        }

        // --- render (uses this worker's own MapContext) ---
        std::string png = worker.render(p, styleUrl);

        // --- store in shared cache ---
        TILE_CACHE.put(key, png);

        return {200, std::move(png), true};
    }
    catch (const std::exception& e) {
        std::cerr << "[ERROR] " << e.what() << "\n";
        return {500, std::string("Render error: ") + e.what(), false};
    }
    catch (...) {
        std::cerr << "[ERROR] unknown exception\n";
        return {500, "Unknown render error", false};
    }
}

int main()
{
    boost::system::error_code ec;
    boost::asio::ssl::context tls_ctx(boost::asio::ssl::context::tlsv12);
    tls_ctx.use_certificate_file("../server.crt", boost::asio::ssl::context::pem);
    tls_ctx.use_private_key_file("../server.key",  boost::asio::ssl::context::pem);

#if (OPENSSL_VERSION_NUMBER >= 0x10002000L)
    // Purpose: negotiate HTTP/2 during TLS handshake (ALPN)
    SSL_CTX_set_alpn_select_cb(
        tls_ctx.native_handle(),
        [](SSL*, const unsigned char** out, unsigned char* outlen,
           const unsigned char* in, unsigned int inlen, void*) -> int {
            const unsigned char h2[] = {2, 'h', '2'};
            if (SSL_select_next_proto((unsigned char**)out, outlen,
                                     h2, sizeof(h2),
                                     in, inlen) == OPENSSL_NPN_NEGOTIATED)
                return SSL_TLSEXT_ERR_OK;
            return SSL_TLSEXT_ERR_NOACK;
        },
        nullptr);
#endif

    std::string style_url = normalizeStyleUrl(
        "https://localhost:8080/style/style.json"
        "?colour=DAY&point=PAPER_CHART&line=LINES"
        "&polygon=SYMBOLIZED_BOUNDARIES&no-global-state=true"
    );

    // --------------------------------------------------------
    //  Worker pool
    //  Purpose: WORKER_COUNT threads, each creating its own
    //           MapContext on its own thread — thread-affine
    //           OpenGL contexts, no sharing, no crash.
    // --------------------------------------------------------
    std::cout << "[INIT] starting " << WORKER_COUNT << " render workers\n";
    WorkerPool pool(WORKER_COUNT);
    POOL = &pool;

    // give workers time to initialize their MapContexts
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout << "[INIT] all workers ready\n";

    http2 server;
    server.num_threads(WORKER_COUNT);

    server.handle("/", [](const request&, const response& res) {
        res.write_head(200);
        res.end("OK\n");
    });

    // Purpose: tile endpoint
    //   - captures path/query by VALUE (req may die after return)
    //   - posts to least-busy worker, returns immediately
    //   - nghttp2 thread is never blocked
    server.handle("/get_tile/", [&](const request& req, const response& res) {
        std::string path  = req.uri().path;
        std::string query = req.uri().raw_query;

        auto resultPromise = std::make_shared<std::promise<RenderResult>>();
        auto resultFuture  = resultPromise->get_future();

        // Worker threads only compute result bytes/status.
        POOL->post([path, query, &style_url, resultPromise](RenderWorker& worker) {
            try {
                resultPromise->set_value(handleTileRequest(worker, path, query, style_url));
            } catch (...) {
                resultPromise->set_exception(std::current_exception());
            }
        });

        RenderResult result;
        try {
            result = resultFuture.get();
        } catch (const std::exception& e) {
            sendError(res, 500, std::string("Worker failure: ") + e.what());
            return;
        } catch (...) {
            sendError(res, 500, "Worker failure");
            return;
        }

        if (result.code == 200 && result.isPng) {
            sendPng(res, result.body);
        } else {
            sendError(res, result.code, result.body);
        }
    });

    std::cout << "[SERVER] https://0.0.0.0:3443\n";

    if (server.listen_and_serve(ec, tls_ctx, "0.0.0.0", "3443")) {
        std::cerr << "[ERROR] " << ec.message() << "\n";
    }

    return 0;
}

