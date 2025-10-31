#include "sha256.h"
#include "xxh32.h"

#include <iostream>
#include <string>


int main() {
    std::string input = "Hello, World!";
    
    // SHA-256 ハッシュ計算
    unsigned char sha256_output[32];
    sha256_hash(reinterpret_cast<const unsigned char*>(input.c_str()), input.size(), sha256_output);
    
    std::cout << "SHA-256: ";
    for (int i = 0; i < 32; ++i) {
        printf("%02x", sha256_output[i]);
    }
    std::cout << std::endl;

    // XXH32 ハッシュ計算
    uint32_t seed = 0; // シード値
    uint32_t xxh32_output = xxh32(input.c_str(), input.size(), seed);
    
    std::cout << "XXH32: " << std::hex << xxh32_output << std::dec << std::endl;

    return 0;
}