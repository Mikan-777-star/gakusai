#include <boost/iostreams/device/mapped_file.hpp>
#include <iostream>
#include <fstream> // 
#include <chrono>

#include "xxh32.h"
#include "sha256.h"


#ifdef _WIN32
#include <windows.h>
#endif

namespace io = boost::iostreams;

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    // (入力も受け取る場合) コンソールの入力コードページも UTF-8 に設定
    // SetConsoleCP(CP_UTF8); 
    #endif
    const std::string filename = "random_file_2gb.bin"; // 2GBのファイル

    try {
        // 読み書きモードでファイルを開く
        io::mapped_file_params params;
        params.path = filename;
        params.flags = io::mapped_file::mapmode::readwrite; // 読み書きモード

        io::mapped_file mmfile;
        mmfile.open(params);

        if (!mmfile.is_open()) {
            std::cerr << "ファイルを開けません: " << filename << std::endl;
            return 1;
        }
        // メモリの先頭ポインタを取得 (char*)
        char* data = mmfile.data();
        size_t size = mmfile.size();

        std::cout << "filesize : " << size << " byte" << std::endl;

        // --- メモリ配列のようにアクセス ---
        
        // SHA-256 ハッシュ計算
        
        auto start_time = std::chrono::high_resolution_clock::now();
        std::cout << "Calculating SHA-256..." << std::endl;
        unsigned char sha256_output[32];
        sha256_hash(reinterpret_cast<const unsigned char*>(data), size, sha256_output);
        
        std::cout << "SHA-256: ";
        for (int i = 0; i < 32; ++i) {
            printf("%02x", sha256_output[i]);
        }
        std::cout << std::endl;
        auto end_time = (std::chrono::high_resolution_clock::now());
        std::cout << "SHA-256 time: " <<  (std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time)).count() << "ms" << std::endl;

        // XXH32 ハッシュ計算
        std::cout << "Calculating XXH32..." << std::endl;
        start_time = std::chrono::high_resolution_clock::now();
        uint32_t seed = 0; // シード値
        uint32_t xxh32_output = xxh32(data, size, seed);
        end_time = std::chrono::high_resolution_clock::now();
        std::cout << "XXH32: " << std::hex << xxh32_output << std::dec << std::endl;
        std::cout << "XXH32 time: " <<  (std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time)).count() << "ms" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "エラー: " << e.what() << std::endl;
    }

    return 0;
}