#include "xxh32.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define XXH_INLINE_ALL

//ここはAIくん提出の値　#defineを使えよというツッコミはなしの方向で
const uint32_t PRIME32_1 = 0x9E3779B1;
const uint32_t PRIME32_2 = 0x85EBCA77;
const uint32_t PRIME32_3 = 0xC2B2AE3D;
const uint32_t PRIME32_4 = 0x27D4EB2F;
const uint32_t PRIME32_5 = 0x165667B1;

//循環左シフト　
uint32_t rotl32(uint32_t x, uint32_t r){
    return (x << r) | (x >> (32 - r));
}

//元が16byte以上のときに使用する　基本的なhashの方法
void mixing(uint32_t* acc_ptr, uint32_t v){
    *acc_ptr += v * PRIME32_2;
    *acc_ptr = rotl32(*acc_ptr, 13);
    *acc_ptr *= PRIME32_1; 
}

//メインの関数
uint32_t xxh32(const char* bytes, size_t size,uint32_t seed){
    uint32_t acc[4], h32;
    size_t index = 0;
    //16byte以上で使用するacc値の初期化
    acc[0] = seed + PRIME32_1 + PRIME32_2;
    acc[1] = seed + PRIME32_2;
    acc[2] = seed;
    acc[3] = seed - PRIME32_1;
    //もし、16byte以上であれば、16byte以下になるまでmixing関数に通す
    while(index + 16 <= size){
        uint32_t* v = (uint32_t*)(bytes + index);
        mixing(acc, v[0]);
        mixing(acc + 1, v[1]);
        mixing(acc + 2, v[2]);
        mixing(acc + 3, v[3]);
        index += 16;
    }

    //もしmixingしたのであれば上を　してないのであれば下を使用する
    if(size >= 16){
        h32 = rotl32(acc[0], 1) + rotl32(acc[1], 7) + rotl32(acc[2], 12) + rotl32(acc[3], 18);
    }else{
        h32 = seed + PRIME32_5;
    }
    //残りを消化していく

    // 4byteを32bitの値とみなして処理
    h32 += size;
    while(index + 4 <= size) {
        uint32_t v = *(uint32_t*)(bytes + index);
        h32 += v * PRIME32_3;
        h32 = rotl32(h32, 17);
        h32 *= PRIME32_4;
        index += 4;
    }

    //のこり1byteづつ処理
    while(index < size){
        uint8_t v = bytes[index];
        h32 += v * PRIME32_5;
        h32 = rotl32(h32, 11);
        h32 *= PRIME32_1;
        index++;
    }

    //AI曰く　雪崩処理と言われるもので、1bitの違いを全体に反映する
    h32 = (h32 ^ (h32 >> 15));
    h32 = (h32 * PRIME32_2);
    h32 = (h32 ^ (h32 >> 13));
    h32 = (h32 * PRIME32_3);
    h32 = (h32 ^ (h32 >> 16));
    
    return h32;
}
