#include <iostream>
#include <string>
#include <asio.hpp>
#include <openssl/ssl.h>
#include <openssl/err.h>

int main() {
    std::cout << "DownloadHelper - HTTPS Client" << std::endl;

    // Initialize OpenSSL
    SSL_library_init();
    SSL_load_error_strings();
    OpenSSL_add_all_algorithms();

    // Example: simple SSL context setup
    SSL_CTX* ctx = SSL_CTX_new(TLS_client_method());
    if (!ctx) {
        std::cerr << "Failed to create SSL context" << std::endl;
        return 1;
    }

    std::cout << "SSL context created successfully" << std::endl;

    // Cleanup
    SSL_CTX_free(ctx);
    EVP_cleanup();
    ERR_free_strings();

    std::cout << "Program finished." << std::endl;
    return 0;
}
