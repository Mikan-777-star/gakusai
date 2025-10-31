#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <iomanip> // 16進数表示 (std::hex) のため
#include <ctime>
#include <chrono>

// xxHashライブラリのヘッダ
#include "xxh32.h" 

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    // (入力も受け取る場合) コンソールの入力コードページも UTF-8 に設定
    // SetConsoleCP(CP_UTF8); 
    #endif
    // 検出されたハッシュ値を保存するマップ
    // Key: ハッシュ値 (XXH32_hash_t)
    // Value: そのハッシュ値を生成した元の入力文字列 (std::string)
    
    std::unordered_map<uint32_t, std::string> found_hashes;

    // ハッシュ計算に使用するシード値 (任意の値でOK)
    const uint32_t seed = 0;

    std::cout << "xxh32 の衝突探索を開始します..." << std::endl;
    auto start_chrono = std::chrono::high_resolution_clock::now();

    // 試行回数の上限 (通常、数万〜数十万回で見つかるはずです)
    const unsigned long long max_attempts = 5000000; // 500万回

    for (unsigned long long i = 0; i < max_attempts; ++i) {
        
        // テスト用の入力文字列を生成 (例: "input_0", "input_1", ...)
        // 単純な連番文字列で試行します
        std::string input_str = "input_" + std::to_string(i);
        
        // xxh32 ハッシュ値を計算
        uint32_t hash_val = xxh32(input_str.c_str(), input_str.length(), seed);

        // マップ（found_hashes）で、このハッシュ値が既に存在するか検索
        auto it = found_hashes.find(hash_val);

        if (it != found_hashes.end()) {
            // --- 衝突発見！ ---
            // マップ内に 'hash_val' と同じキーが既に見つかった
            std::cout << "\n--- 衝突を発見しました！ ---" << std::endl;
            std::cout << "試行回数: " << (i + 1) << " 回" << std::endl;
            
            // std::hex と std::setw, std::setfill を使って0埋め8桁の16進数で表示
            std::cout << "ハッシュ値 (16進): 0x" 
                      << std::hex << std::setw(8) << std::setfill('0') 
                      << hash_val << std::dec << std::endl;
                      
            std::cout << "入力 1: \"" << it->second << "\"" << std::endl;
            std::cout << "入力 2: \"" << input_str << "\"" << std::endl;
            auto end_chrono = std::chrono::high_resolution_clock::now();
            std::cout << "探索時間: " << (std::chrono::duration_cast<std::chrono::milliseconds>(end_chrono - start_chrono)).count() << "m秒" << std::endl;
            // プログラムを正常終了
            return 0;
        } else {
            // 衝突なし。マップに現在のハッシュ値と入力文字列を保存
            found_hashes[hash_val] = input_str;
        }

        // 進捗表示 (10万回ごと)
        if ((i + 1) % 100000 == 0) {
            std::cout << (i + 1) << " 回試行... (衝突なし)" << std::endl;
        }
    }

    // 上限回数試行しても見つからなかった場合
    std::cout << "\n" << max_attempts << " 回試行しましたが、衝突は見つかりませんでした。" << std::endl;
    std::cout << "試行回数を増やすか、入力文字列のパターンを変更してみてください。" << std::endl;

    return 1;
}