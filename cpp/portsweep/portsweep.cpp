#include <arpa/inet.h>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <mutex>
#include <netdb.h>
#include <string>
#include <thread>
#include <vector>
#include <sys/socket.h>
#include <unistd.h>

static bool tryConnect(const std::string &host, int port, int timeoutSec) {
    struct addrinfo hints {};
    struct addrinfo *res = nullptr;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    std::string portStr = std::to_string(port);
    if (getaddrinfo(host.c_str(), portStr.c_str(), &hints, &res) != 0) {
        return false;
    }

    bool ok = false;
    for (auto rp = res; rp != nullptr; rp = rp->ai_next) {
        int sock = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sock == -1) {
            continue;
        }
        struct timeval tv {};
        tv.tv_sec = timeoutSec;
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        if (connect(sock, rp->ai_addr, rp->ai_addrlen) == 0) {
            ok = true;
            close(sock);
            break;
        }
        close(sock);
    }
    freeaddrinfo(res);
    return ok;
}

int main(int argc, char **argv) {
    if (argc < 4) {
        std::cerr << "usage: " << argv[0] << " <host> <start-port> <end-port> [threads]" << std::endl;
        return 1;
    }

    std::string host = argv[1];
    int start = std::atoi(argv[2]);
    int end = std::atoi(argv[3]);
    int threadCount = argc > 4 ? std::atoi(argv[4]) : 50;

    std::atomic<int> next(start);
    std::mutex printMutex;
    std::vector<std::thread> workers;

    for (int i = 0; i < threadCount; i++) {
        workers.emplace_back([&]() {
            while (true) {
                int port = next.fetch_add(1);
                if (port > end) {
                    return;
                }
                if (tryConnect(host, port, 1)) {
                    std::lock_guard<std::mutex> lock(printMutex);
                    std::cout << host << ":" << port << " open" << std::endl;
                }
            }
        });
    }

    for (auto &t : workers) {
        t.join();
    }
    return 0;
}
