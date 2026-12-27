#include <cctype>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

static bool isPrintable(unsigned char c) {
    return c >= 0x20 && c <= 0x7E;
}

static void scanAscii(const std::vector<unsigned char> &data, int minLen) {
    std::string current;
    for (size_t i = 0; i < data.size(); i++) {
        if (isPrintable(data[i])) {
            current.push_back((char)data[i]);
        } else {
            if ((int)current.size() >= minLen) {
                std::cout << "ascii@" << (i - current.size()) << ": " << current << std::endl;
            }
            current.clear();
        }
    }
    if ((int)current.size() >= minLen) {
        std::cout << "ascii@" << (data.size() - current.size()) << ": " << current << std::endl;
    }
}

static void scanUtf16(const std::vector<unsigned char> &data, int minLen) {
    std::string current;
    size_t start = 0;
    size_t i = 0;
    while (i + 1 < data.size()) {
        if (isPrintable(data[i]) && data[i + 1] == 0) {
            if (current.empty()) {
                start = i;
            }
            current.push_back((char)data[i]);
            i += 2;
        } else {
            if ((int)current.size() >= minLen) {
                std::cout << "utf16@" << start << ": " << current << std::endl;
            }
            current.clear();
            i += 1;
        }
    }
    if ((int)current.size() >= minLen) {
        std::cout << "utf16@" << start << ": " << current << std::endl;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <file> [min-length]" << std::endl;
        return 1;
    }

    int minLen = argc > 2 ? std::atoi(argv[2]) : 4;

    std::ifstream in(argv[1], std::ios::binary);
    if (!in) {
        std::cerr << "cannot open " << argv[1] << std::endl;
        return 1;
    }

    std::vector<unsigned char> data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    scanAscii(data, minLen);
    scanUtf16(data, minLen);

    return 0;
}
