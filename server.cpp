// #include <iostream>
// #include <nghttp2/asio_http2_server.h>

// using namespace nghttp2::asio_http2;
// using namespace nghttp2::asio_http2::server;

// int main() {

//     boost::system::error_code ec;
//     http2 server;

//     server.handle("/", [](const request &req, const response &res) {

//         std::string body = "Hello HTTP/2 Server Working!\n";

//         res.write_head(200);
//         res.end(body);
//     });

//     std::cout << "Server started on port 3000\n";

//     if (server.listen_and_serve(ec, "0.0.0.0", "3000")) {
//         std::cerr << ec.message() << std::endl;
//     }

//     return 0;
// }


#include <iostream>
#include <nghttp2/asio_http2_server.h>
#include <boost/asio/ssl/context.hpp>
#include <openssl/ssl.h>

using namespace nghttp2::asio_http2;
using namespace nghttp2::asio_http2::server;

int main() {
    boost::system::error_code ec;

    // Create TLS context
    boost::asio::ssl::context tls_ctx(boost::asio::ssl::context::tlsv12);

    // Load certificate and private key
    tls_ctx.use_certificate_file("../server.crt", boost::asio::ssl::context::pem);
    tls_ctx.use_private_key_file("../server.key", boost::asio::ssl::context::pem);

    // Enable HTTP/2 via ALPN
#if (OPENSSL_VERSION_NUMBER >= 0x10002000L)
    SSL_CTX_set_alpn_select_cb(
        tls_ctx.native_handle(),
        [](SSL* ssl, const unsigned char** out, unsigned char* outlen,
           const unsigned char* in, unsigned int inlen, void* arg) -> int {
            // Advertise h2 (HTTP/2)
            const unsigned char alpn_h2[] = {2, 'h', '2'};
            if (SSL_select_next_proto((unsigned char**)out, outlen,
                                      alpn_h2, sizeof(alpn_h2),
                                      in, inlen) == OPENSSL_NPN_NEGOTIATED) {
                return SSL_TLSEXT_ERR_OK;
            }
            return SSL_TLSEXT_ERR_NOACK;
        },
        nullptr);
#endif

    http2 server;

    server.handle("/", [](const request& req, const response& res) {
        res.write_head(200);
        res.end("Hello HTTPS HTTP/2 Working!\n");
    });

    std::cout << "HTTPS HTTP/2 Server running at https://localhost:3443\n";

    // HTTPS Listen
    if (server.listen_and_serve(ec, tls_ctx, "0.0.0.0", "3443")) {
        std::cerr << "Error: " << ec.message() << std::endl;
    }

    return 0;
}

