#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <iomanip> // 16進数表示
#include <chrono>

#include "sha256.h"

#ifdef _WIN32
#include <windows.h>
#endif

#define SHA256_DIGEST_LENGTH 32

// SHA-256のハッシュ値 (256ビット = 32バイト) を
// unordered_map のキーとして使えるように std::string に変換する
std::string hash_to_string(const unsigned char* hash_bytes) {
    // 32バイトの生データをそのままstringに格納
    return std::string(reinterpret_cast<const char*>(hash_bytes), SHA256_DIGEST_LENGTH);
}

// ハッシュ値を16進数で表示するヘルパー関数
void print_hash(const unsigned char* hash_bytes) {
    std::cout << "0x";
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') 
                  << static_cast<int>(hash_bytes[i]);
    }
    std::cout << std::dec << std::endl;
}


int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    #endif

    // 検出されたハッシュ値を保存するマップ
    // Key: ハッシュ値 (32バイトをstd::stringとして保存)
    // Value: そのハッシュを生成した元の入力文字列 (std::string)
    
    // std::unordered_map<std::string, std::string> found_hashes;
    // メモリ節約のため、元の文字列を保存せず、衝突検出のみを行う
    std::unordered_map<std::string, unsigned long long> found_hashes;


    std::cout << "SHA-256 の衝突探索を開始します..." << std::endl;
    auto start_chrono = std::chrono::high_resolution_clock::now();

    // 試行回数の上限 (xxh32と同じ回数)
    const unsigned long long max_attempts = 5000000; // 500万回

    // SHA-256のハッシュ値を格納するバッファ (32バイト)
    unsigned char hash_val[32];

    for (unsigned long long i = 0; i < max_attempts; ++i) {
        
        // テスト用の入力文字列を生成
        std::string input_str = "input_" + std::to_string(i);
        
        // SHA-256 ハッシュ値を計算
        sha256_hash(
            reinterpret_cast<const unsigned char*>(input_str.c_str()), 
            input_str.length(), 
            hash_val
        );

        // ハッシュ値をマップのキー用にstringに変換
        std::string hash_key = hash_to_string(hash_val);

        // マップ（found_hashes）で、このハッシュ値が既に存在するか検索
        auto it = found_hashes.find(hash_key);

        if (it != found_hashes.end()) {
            // --- 衝突発見！ --- (理論上、この回数では絶対に到達しません)
            std::cout << "\n--- 衝突を発見しました！ (天文学的確率) ---" << std::endl;
            std::cout << "試行回数: " << (i + 1) << " 回" << std::endl;
            
            std::cout << "ハッシュ値 (16進): ";
            print_hash(hash_val);
                     
            std::cout << "入力 1 (試行 " << it->second << " 回目)" << std::endl;
            std::cout << "入力 2 (試行 " << i << " 回目): \"" << input_str << "\"" << std::endl;
            auto end_chrono = std::chrono::high_resolution_clock::now();
            std::cout << "探索時間: " << (std::chrono::duration_cast<std::chrono::milliseconds>(end_chrono - start_chrono)).count() << "m秒" << std::endl;
            
            return 0;
        } else {
            // 衝突なし。マップに現在のハッシュ値と試行回数を保存
            found_hashes[hash_key] = i;
        }

        // 進捗表示 (10万回ごと)
        if ((i + 1) % 100000 == 0) {
            std::cout << (i + 1) << " 回試行... (衝突なし)" << std::endl;
        }
    }

    auto end_chrono = std::chrono::high_resolution_clock::now();
    long long duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_chrono - start_chrono).count();

    // 上限回数試行しても見つからなかった場合 (必ずこちらに来ます)
    std::cout << "\n" << max_attempts << " 回試行しました (" << duration_ms << "m秒)。" << std::endl;
    std::cout << "SHA-256 の衝突は見つかりませんでした。" << std::endl;
    std::cout << "（理論通り、衝突の発見は計算上不可能です）" << std::endl;

    return 1;
}