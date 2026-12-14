#include "aes128.h"
#include "aes128_sbox.h"
#include <stdint.h>


static uint32_t rotate_word(uint32_t word);

static uint32_t sub_word(uint32_t word);

// RC[j] = 2 * RC[j-1]，乘法是定义在GF(2^8)上的
const unsigned char rcon[10] = {0x01,0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36};

// 工具函数：对32位无符号整数 x 循环左移 n 位
// static inline: 限制作用域在当前文件，并建议编译器内联展开（减少函数调用开销）
static inline uint32_t rotl32(uint32_t x, unsigned int n) {
    // 1. 防止越界：循环左移 32 位等于没移，移 33 位等于移 1 位。
    // 使用按位与（& 31）相当于 n % 32，但位运算执行速度比取模运算更快。
    n &= 31; 
    
    // 2. 处理 n == 0 的特殊情况，并执行循环移位：
    // 如果 n 为 0，直接返回 x。
    // 否则，执行 (x << n) | (x >> (32 - n))。
    return n ? (x << n) | (x >> (32 - n)) : x;
}


/*
 * 轮密钥扩展算法（AES-128）：将 16 字节主密钥扩展为 176 字节
 *（= 11 个 16 字节子密钥），写入 round_keys。
 *
 *   1， 将 key 复制进 round_keys[0..15]
 *   2. 逐 4 字节字（word）生成 round_keys[16] .. round_keys[175]：
 *       w[i] = w[i-1] ^ w[i-4]
 *   3. 如果 i 是 4 的倍数，那么就用特殊的算法计算 
 */
void aes128_key_expansion(uint32_t round_keys[44], const unsigned char *key){
    // 这个函数签名借鉴的是stalling书的伪代码设计
    uint32_t temp;
    size_t i;
    
    for(i = 0; i < 4; i++){
        round_keys[i] = (uint32_t)key[4*i] << 24 ^
                        (uint32_t)key[4*i+1] << 16 & 0x00FF0000 ^
                        (uint32_t)key[4*i+2] << 8 & 0x0000FF00 ^
                        (uint32_t)key[4*i+3] & 0x000000FF;
    }
    for(i = 4; i < 44; i++){
        temp = round_keys[i-1];
        if ((i % 4) == 0) {
            temp = sub_word(rotate_word(temp)) ^ ((uint32_t)rcon[i / 4 -1]) << 24;
        }
        round_keys[i] = round_keys[i-4] ^ temp;
    }
}

// 字循环：将输入的字(4字节长)循环左移一个字节
static uint32_t rotate_word(uint32_t word){
    return rotl32(word, 8);
}

// 字代替：将输入字的每个字节去S盒查表替换
static uint32_t sub_word(uint32_t word){
    uint32_t result = 0;
    size_t i;
    for(i = 0; i < 4; i++){
        result ^= (uint32_t)aes128_sbox[(uint8_t)(word >> (8*i))] << (8*i); 
    }
    return result;
}



