#include "sha256.h"
#include <string.h> 
#include <stdint.h> 
#include <stdio.h> 
#include <stdlib.h> 

// junkan_shift_rightくんのおしゃれな書き方…　この数年で私は成長しました
#define ROTR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))

// 初期ハッシュ値 (H0-H7)
static const uint32_t H[] = {
    0x6a09e667UL, 0xbb67ae85UL, 0x3c6ef372UL, 0xa54ff53aUL,
    0x510e527fUL, 0x9b05688cUL, 0x1f83d9abUL, 0x5be0cd19UL
};

// ラウンド定数 (K0-K63)
static const uint32_t K[] = {
    0x428a2f98UL, 0x71374491UL, 0xb5c0fbcfUL, 0xe9b5dba5UL, 0x3956c25bUL, 0x59f111f1UL, 0x923f82a4UL, 0xab1c5ed5UL,
    0xd807aa98UL, 0x12835b01UL, 0x243185beUL, 0x550c7dc3UL, 0x72be5d74UL, 0x80deb1feUL, 0x9bdc06a7UL, 0xc19bf174UL,
    0xe49b69c1UL, 0xefbe4786UL, 0x0fc19dc6UL, 0x240ca1ccUL, 0x2de92c6fUL, 0x4a7484aaUL, 0x5cb0a9dcUL, 0x76f988daUL,
    0x983e5152UL, 0xa831c66dUL, 0xb00327c8UL, 0xbf597fc7UL, 0xc6e00bf3UL, 0xd5a79147UL, 0x06ca6351UL, 0x14292967UL,
    0x27b70a85UL, 0x2e1b2138UL, 0x4d2c6dfcUL, 0x53380d13UL, 0x650a7354UL, 0x766a0abbUL, 0x81c2c92eUL, 0x92722c85UL,
    0xa2bfe8a1UL, 0xa81a664bUL, 0xc24b8b70UL, 0xc76c51a3UL, 0xd192e819UL, 0xd6990624UL, 0xf40e3585UL, 0x106aa070UL,
    0x19a4c116UL, 0x1e376c08UL, 0x2748774cUL, 0x34b0bcb5UL, 0x391c0cb3UL, 0x4ed8aa4aUL, 0x5b9cca4fUL, 0x682e6ff3UL,
    0x748f82eeUL, 0x78a5636fUL, 0x84c87814UL, 0x8cc70208UL, 0x90befffaUL, 0xa4506cebUL, 0xbef9a3f7UL, 0xc67178f2UL
};

// ビッグエンディアンからホストバイトオーダーへの変換 (32ビット)
static uint32_t big_endian_to_host_32(const unsigned char *bytes) {
    return ((uint32_t)bytes[0] << 24) |
           ((uint32_t)bytes[1] << 16) |
           ((uint32_t)bytes[2] << 8)  |
           ((uint32_t)bytes[3]);
}

// ホストバイトオーダーからビッグエンディアンへの変換 (32ビット)
static void host_to_big_endian_32(uint32_t val, unsigned char *bytes) {
    bytes[0] = (unsigned char)((val >> 24) & 0xFF);
    bytes[1] = (unsigned char)((val >> 16) & 0xFF);
    bytes[2] = (unsigned char)((val >> 8) & 0xFF);
    bytes[3] = (unsigned char)(val & 0xFF);
}

void sha256_hash(const unsigned char *message, size_t len, unsigned char *output_hash) {
    uint32_t h[8];
    memcpy(h, H, sizeof(H)); // 初期ハッシュ値をコピー

    // メッセージのパディング
    size_t original_len_bits = len * 8;
    size_t padded_len_bits = ((original_len_bits + 1 + 64 + 511) / 512) * 512; // +1 for '1', +64 for length, +511 for ceiling to 512 multiple
    size_t padded_len_bytes = padded_len_bits / 8;

    unsigned char *padded_message = (unsigned char *)malloc(padded_len_bytes);
    if (padded_message == NULL) {
        // エラー処理
        return;
    }
    memset(padded_message, 0, padded_len_bytes);
    memcpy(padded_message, message, len);

    padded_message[len] = 0x80; // '1'ビットを追加

    // 元の長さを64ビットで追加 (ビッグエンディアン)
    uint64_t original_len_bits_be = (uint64_t)original_len_bits;
    // ホストバイトオーダーからビッグエンディアンへの変換
    padded_message[padded_len_bytes - 8] = (unsigned char)((original_len_bits_be >> 56) & 0xFF);
    padded_message[padded_len_bytes - 7] = (unsigned char)((original_len_bits_be >> 48) & 0xFF);
    padded_message[padded_len_bytes - 6] = (unsigned char)((original_len_bits_be >> 40) & 0xFF);
    padded_message[padded_len_bytes - 5] = (unsigned char)((original_len_bits_be >> 32) & 0xFF);
    padded_message[padded_len_bytes - 4] = (unsigned char)((original_len_bits_be >> 24) & 0xFF);
    padded_message[padded_len_bytes - 3] = (unsigned char)((original_len_bits_be >> 16) & 0xFF);
    padded_message[padded_len_bytes - 2] = (unsigned char)((original_len_bits_be >> 8) & 0xFF);
    padded_message[padded_len_bytes - 1] = (unsigned char)(original_len_bits_be & 0xFF);

    // 512ビットのブロックごとに処理
    for (size_t i = 0; i < padded_len_bytes; i += 64) {
        uint32_t w[64];
        // 最初の16ワード
        for (int j = 0; j < 16; ++j) {
            w[j] = big_endian_to_host_32(&padded_message[i + j * 4]);
        }

        // 17番目以降のワードを生成
        for (int j = 16; j < 64; ++j) {
            uint32_t s0 = ROTR(w[j-15], 7) ^ ROTR(w[j-15], 18) ^ (w[j-15] >> 3);
            uint32_t s1 = ROTR(w[j-2], 17) ^ ROTR(w[j-2], 19) ^ (w[j-2] >> 10);
            w[j] = (w[j-16] + s0 + w[j-7] + s1); // & 0xFFFFFFFF はuint32_tで自動的に行われる
        }

        // 圧縮関数 (ワーキング変数の初期化)
        uint32_t a = h[0];
        uint32_t b = h[1];
        uint32_t c = h[2];
        uint32_t d = h[3];
        uint32_t e = h[4];
        uint32_t f = h[5];
        uint32_t g = h[6];
        uint32_t _h = h[7];

        // 64ラウンドの計算
        for (int j = 0; j < 64; ++j) {
            uint32_t S1 = ROTR(e, 6) ^ ROTR(e, 11) ^ ROTR(e, 25);
            uint32_t ch = (e & f) ^ (~e & g);
            uint32_t temp1 = (_h + S1 + ch + K[j] + w[j]);

            uint32_t S0 = ROTR(a, 2) ^ ROTR(a, 13) ^ ROTR(a, 22);
            uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            uint32_t temp2 = (S0 + maj);

            _h = g;
            g = f;
            f = e;
            e = (d + temp1);
            d = c;
            c = b;
            b = a;
            a = (temp1 + temp2);
        }

        // ハッシュ値の更新
        h[0] += a;
        h[1] += b;
        h[2] += c;
        h[3] += d;
        h[4] += e;
        h[5] += f;
        h[6] += g;
        h[7] += _h;
    }

    // 最終的なハッシュ値の生成
    // 8つの32ビット値をビッグエンディアンのバイト配列に変換
    for (int j = 0; j < 8; ++j) {
        host_to_big_endian_32(h[j], &output_hash[j * 4]);
    }

    free(padded_message);
}


