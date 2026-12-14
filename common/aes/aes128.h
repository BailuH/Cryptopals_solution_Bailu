#ifndef AES128_H
#define AES128_H

#include <stddef.h>
#include <stdint.h>
#include "aes128_sbox.h"

/*
 * 状态排布：16 字节块按列优先（column-major）存储，即
 *   state[col*4 + row]
 * 所以 state[0..3] 是第 0 列，state[4..7] 是第 1 列，以此类推。
 * 明文块通过 memcpy 直接写入 state[16] 完成排布，无需额外转换函数。
 */

/*
 * SubBytes / InvSubBytes：将 state 的每个字节查 S 盒（或逆 S 盒）表，原地替换。
 */
void aes128_sub_bytes(unsigned char *state);
void aes128_inv_sub_bytes(unsigned char *state);

/*
 * ShiftRows / InvShiftRows：将 state 矩阵的每一行做循环左移
 *（0/1/2/3 位）或循环右移（0/3/2/1 位），原地操作。
 */
void aes128_shift_rows(unsigned char *state);
void aes128_inv_shift_rows(unsigned char *state);

/*
 * MixColumns / InvMixColumns：对 state 的每列在 GF(2^8) 域上做变换，原地操作。
 */
void aes128_mix_columns(unsigned char *state);
void aes128_inv_mix_columns(unsigned char *state);

/*
 * AddRoundKey：将 state 与一个 16 字节子密钥逐字节 XOR，原地操作。
 */
void aes128_add_round_key(unsigned char *state, const uint32_t *round_key);

/*
 * KeyExpansion：将 16 字节主密钥扩展为 176 字节 = 11 个子密钥
 *（每个 16 字节），写入 round_keys。
 */
void aes128_key_expansion(uint32_t round_keys[44], const unsigned char *key);

/*
 * 顶层分组密码（ECB 构建块）。out/in/key 各为 16 字节。
 */
void aes128_encrypt(unsigned char *out, const unsigned char *in, const unsigned char *key);
void aes128_decrypt(unsigned char *out, const unsigned char *in, const unsigned char *key);

#endif
