#include "aes128.h"
#include "aes128_sbox.h"

/*
 * 正向字节代替变换：将 state 的每个字节查 aes128_sbox 表替换，原地操作。
 * 作用于 16 字节列优先 state。
 */
void aes128_sub_bytes(unsigned char *state){
    size_t col,row;
    unsigned char high_nipple, low_nipple;
    for(col = 0; col < 4; col++){
        for(row = 0; row < 4; row++){
            high_nipple = state[4*col+row] >> 4;
            low_nipple = state[4*col+row] & 0x0f;
            // 高4位作为行值，低4位作为列值查表
            state[4*col+row] = aes128_sbox[16*high_nipple+low_nipple];
        }
    }
}

/*
 * 逆向字节代替变换：将 state 的每个字节查 aes128_inv_sbox 表替换，原地操作。
 */
void aes128_inv_sub_bytes(unsigned char *state){
    size_t col,row;
    unsigned char high_nipple, low_nipple;
    for(col = 0; col < 4; col++){
        for(row = 0; row < 4; row++){
            high_nipple = state[4*col+row] >> 4;
            low_nipple = state[4*col+row] & 0x0f;
            // 高4位作为行值，低4位作为列值查表
            state[4*col+row] = aes128_inv_sbox[16*high_nipple+low_nipple];
        }
    }
}

/*
 * 正向行移位变换：将 4x4 state（列优先读取）的每一行循环左移，
 * 第 0 行不移，第 1 行左移 1 位，第 2 行左移 2 位，第 3 行左移 3 位。
 * 原地操作。需用临时副本避免覆盖。
 */
void aes128_shift_rows(unsigned char *state){
    // 这里的另一种写法是写一个shift_table,然后直接遍历状态，转换为查表操作
    size_t col,row;
    // 第1行左移一位
    row = 1;
    col = 0;
    unsigned char tmp = state[4*col+row];
    for(col = 1; col < 4; col++){
        state[4*(col-1)+row] = state[4*col+row];
    }
    state[4*(col-1)+row] = tmp;

    // 第2行左移两位
    row = 2;
    unsigned char tmp1 = state[4*0+row];
    unsigned char tmp2 = state[4*1+row];
    for(col = 2; col < 4; col++){
        state[4*(col-2)+row] = state[4*col+row];
    }
    state[4*(col-2)+row] = tmp1;
    state[4*(col-1)+row] = tmp2;

    // 第3行左移三位（等价于右移一位）
    row = 3;
    col = 3;
    tmp = state[4*col+row];
    for(col = 3; col > 0; col--){// 踩坑：size_t 不能遍历到负数！
        state[4*col+row] = state[4*(col-1)+row];
    }
    state[4*col+row] = tmp;
}

/*
 * 逆向行移位变换：将每一行循环右移，移位量与 ShiftRows 互为反向
 *（第 0 行不移，第 1 行右移 1 位，第 2 行右移 2 位，第 3 行右移 3 位）。原地操作。
 */
void aes128_inv_shift_rows(unsigned char *state){
    // 这里的另一种写法是写一个shift_table,然后直接遍历状态，转换为查表操作
    size_t col,row;

    // 第3行左移三位（等价于右移一位）
    row = 1;
    col = 3;
    unsigned char tmp = state[4*col+row];
    for(col = 3; col > 0; col--){// 踩坑：size_t 不能遍历到负数！
        state[4*col+row] = state[4*(col-1)+row];
    }
    state[4*col+row] = tmp;

    // 第2行右移两位（与左移两位等价）
    row = 2;
    unsigned char tmp1 = state[4*0+row];
    unsigned char tmp2 = state[4*1+row];
    for(col = 2; col < 4; col++){
        state[4*(col-2)+row] = state[4*col+row];
    }
    state[4*(col-2)+row] = tmp1;
    state[4*(col-1)+row] = tmp2;

    // 右移3位等价于左移1位
    row = 3;
    col = 0;
    tmp = state[4*col+row];
    for(col = 1; col < 4; col++){
        state[4*(col-1)+row] = state[4*col+row];
    }
    state[4*(col-1)+row] = tmp;
}

/*
 * 轮密钥加变换——原地操作。
 */
void aes128_add_round_key(unsigned char *state, const uint32_t *round_key){
    size_t col, row;
    for(col = 0; col < 4; col++){
        for(row = 0; row < 4; row++){
            state[4*col+row] = (uint8_t)(round_key[col] >> (8*(3-row))) ^ state[4*col+row]; 
        }
    }
}

/*
 * aes128_encrypt：完整 AES-128 块加密。out/in/key 各 16 字节。
 *   - key_expansion：16 字节主密钥 -> 44 个字的 round_keys（11 组 x 4 字）
 *   - state = in；AddRoundKey(state, round_keys[0..3])（第 0 组）
 *   - 第 1..9 轮：SubBytes、ShiftRows、MixColumns、AddRoundKey(round_keys[4*r .. 4*r+3])
 *   - 第 10 轮：SubBytes、ShiftRows、AddRoundKey（不执行 MixColumns）
 *   - out = state
 */
void aes128_encrypt(unsigned char *out, const unsigned char *in, const unsigned char *key){
    // 先进行密钥扩展
    uint32_t round_keys[44], *round_key;
    aes128_key_expansion(round_keys, key);

    // 初始变换（第一次密钥加）
    size_t i;
    round_key = round_keys;
    for(i = 0; i < 16; i++){
        out[i] = in[i];
    }
    aes128_add_round_key(out, round_key);

    // 1~9 轮密钥变换
    for(i = 0; i < 9; i++){
        aes128_sub_bytes(out);
        aes128_shift_rows(out);
        aes128_mix_columns(out);
        round_key = round_key + 4;
        aes128_add_round_key(out, round_key);
    }
    // 第10轮密钥变换
    aes128_sub_bytes(out);
    aes128_shift_rows(out);
    round_key = round_key + 4;
    aes128_add_round_key(out, round_key);
}

/*
 * aes128_decrypt：完整 AES-128 块解密。out/in/key 各 16 字节。
 *   - 先 AddRoundKey（用最后一组子密钥 round_keys[40..43]）
 *   - 对 r = 9..1：InvShiftRows、InvSubBytes、AddRoundKey(round_keys[4*r .. 4*r+3])、InvMixColumns
 *   - 最后：InvShiftRows、InvSubBytes、AddRoundKey(round_keys[0..3])（不执行 InvMixColumns）
 */
void aes128_decrypt(unsigned char *out, const unsigned char *in, const unsigned char *key){
    // 先进行密钥扩展
    uint32_t round_keys[44], *round_key;
    aes128_key_expansion(round_keys, key);

    // 初始变换（第一次密钥加）
    size_t i;
    round_key = &round_keys[40];
    for(i = 0; i < 16; i++){
        out[i] = in[i];
    }
    aes128_add_round_key(out, round_key);

    // 1~9 轮密钥变换
    for(i = 0; i < 9; i++){
        aes128_inv_shift_rows(out);
        aes128_inv_sub_bytes(out);
        round_key = round_key - 4;
        aes128_add_round_key(out, round_key);
        aes128_inv_mix_columns(out);
    }
    // 第10轮密钥变换
    aes128_inv_shift_rows(out);
    aes128_inv_sub_bytes(out);
    round_key = round_key - 4;
    aes128_add_round_key(out, round_key);
}
