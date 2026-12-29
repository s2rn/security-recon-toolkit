#include <netdb.h>
#include <openssl/err.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <stdio.h>
#include <stdlib.h>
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
        ERR_print_errors_fp(stderr);
        return 1;
    }

    STACK_OF(X509) *chain = SSL_get_peer_cert_chain(ssl);
    int chainLen = chain ? sk_X509_num(chain) : 0;
    printf("chain length: %d\n", chainLen);

    for (int i = 0; i < chainLen; i++) {
        X509 *cert = sk_X509_value(chain, i);

        char subject[512], issuer[512];
        X509_NAME_oneline(X509_get_subject_name(cert), subject, sizeof(subject));
        X509_NAME_oneline(X509_get_issuer_name(cert), issuer, sizeof(issuer));

        printf("cert[%d] subject: %s\n", i, subject);
        printf("cert[%d] issuer:  %s\n", i, issuer);

        ASN1_TIME *notAfter = X509_get_notAfter(cert);
        BIO *bio = BIO_new(BIO_s_mem());
        ASN1_TIME_print(bio, notAfter);
        char buf[128] = {0};
        BIO_read(bio, buf, sizeof(buf) - 1);
        BIO_free(bio);
        printf("cert[%d] expires: %s\n", i, buf);
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sock);
    return 0;
}
