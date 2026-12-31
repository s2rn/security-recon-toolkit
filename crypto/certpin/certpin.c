#include <netdb.h>
#include <openssl/evp.h>
#include <openssl/sha.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static int connectHost(const char *host, const char *port) {
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host, port, &hints, &res) != 0) {
        return -1;
    }

    int sock = -1;
    for (struct addrinfo *rp = res; rp != NULL; rp = rp->ai_next) {
        sock = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sock == -1) continue;
        if (connect(sock, rp->ai_addr, rp->ai_addrlen) == 0) break;
        close(sock);
        sock = -1;
    }
    freeaddrinfo(res);
    return sock;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <host> [port]\n", argv[0]);
        return 1;
    }

    const char *host = argv[1];
    const char *port = argc > 2 ? argv[2] : "443";

    int sock = connectHost(host, port);
    if (sock < 0) {
        fprintf(stderr, "connection failed\n");
        return 1;
    }

    SSL_library_init();
    SSL_CTX *ctx = SSL_CTX_new(TLS_client_method());
    SSL *ssl = SSL_new(ctx);
    SSL_set_tlsext_host_name(ssl, host);
    SSL_set_fd(ssl, sock);

    if (SSL_connect(ssl) != 1) {
        fprintf(stderr, "TLS handshake failed\n");
        return 1;
    }

    X509 *cert = SSL_get_peer_certificate(ssl);
    if (!cert) {
        fprintf(stderr, "no certificate presented\n");
        return 1;
    }

    EVP_PKEY *pubkey = X509_get_pubkey(cert);
    unsigned char *derBuf = NULL;
    int derLen = i2d_PUBKEY(pubkey, &derBuf);

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(derBuf, (size_t)derLen, hash);

    printf("Subject Public Key Info SHA-256 pin:\n");
    printf("sha256/");
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    unsigned char certHash[SHA256_DIGEST_LENGTH];
    unsigned char *certDer = NULL;
    int certDerLen = i2d_X509(cert, &certDer);
    SHA256(certDer, (size_t)certDerLen, certHash);
    printf("full certificate SHA-256 fingerprint:\n");
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", certHash[i]);
    }
    printf("\n");

    OPENSSL_free(derBuf);
    OPENSSL_free(certDer);
    EVP_PKEY_free(pubkey);
    X509_free(cert);
    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sock);
    return 0;
}
