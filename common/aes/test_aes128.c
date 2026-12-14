/*
 * 临时验证用：逐个函数用 s1-c7/s1-c7-vectors.md 里的向量自检。
 * 编译：
 *   gcc -g -Wall -Wextra -pedantic -Icommon/aes \
 *       common/aes/aes128.c common/aes/test_aes128.c \
 *       -o /tmp/opencode/test_aes128
 */
#include "aes128.h"
#include <stdio.h>
#include <string.h>

static int test_sub_bytes(void)
{
    static const unsigned char in[16]  = { 0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70,
                                            0x80, 0x90, 0xa0, 0xb0, 0xc0, 0xd0, 0xe0, 0xf0 };
    static const unsigned char exp[16] = { 0x63, 0xca, 0xb7, 0x04, 0x09, 0x53, 0xd0, 0x51,
                                            0xcd, 0x60, 0xe0, 0xe7, 0xba, 0x70, 0xe1, 0x8c };
    unsigned char state[16];
    memcpy(state, in, 16);
    aes128_sub_bytes(state);
    if (memcmp(state, exp, 16) != 0) {
        printf("FAIL sub_bytes:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", state[i], exp[i],
                   (state[i] != exp[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS sub_bytes\n");
    return 0;
}

static int test_inv_sub_bytes(void)
{
    static const unsigned char in[16]  = { 0x7a, 0x9f, 0x10, 0x27, 0x89, 0xd5, 0xf5, 0x0b,
                                            0x2b, 0xef, 0xfd, 0x9f, 0x3d, 0xca, 0x4e, 0xa7 };
    static const unsigned char exp[16] = { 0xbd, 0x6e, 0x7c, 0x3d, 0xf2, 0xb5, 0x77, 0x9e,
                                            0x0b, 0x61, 0x21, 0x6e, 0x8b, 0x10, 0xb6, 0x89 };
    unsigned char state[16];
    memcpy(state, in, 16);
    aes128_inv_sub_bytes(state);
    if (memcmp(state, exp, 16) != 0) {
        printf("FAIL inv_sub_bytes:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", state[i], exp[i],
                   (state[i] != exp[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS inv_sub_bytes\n");
    return 0;
}

static int test_add_round_key(void)
{
    static const unsigned char state_in[16]  = { 0x7a, 0xd5, 0xfd, 0xa7, 0x89, 0xef, 0x4e, 0x27,
                                                  0x2b, 0xca, 0x10, 0x0b, 0x3d, 0x9f, 0xf5, 0x9f };
    /* r10，按大端打包成 4 个字 */
    static const uint32_t rk[4]              = { 0x13111d7f, 0xe3944a17, 0xf307a78b, 0x4d2b30c5 };
    static const unsigned char exp[16]       = { 0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
                                                  0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a };
    unsigned char state[16];
    memcpy(state, state_in, 16);
    aes128_add_round_key(state, rk);
    if (memcmp(state, exp, 16) != 0) {
        printf("FAIL add_round_key:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", state[i], exp[i],
                   (state[i] != exp[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS add_round_key\n");
    return 0;
}

static int test_key_expansion(void)
{
    static const unsigned char key[16] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                                           0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
    /* 正向 r0..r10，共 176 字节 */
    static const unsigned char exp[176] = {
        0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f,
        0xd6,0xaa,0x74,0xfd,0xd2,0xaf,0x72,0xfa,0xda,0xa6,0x78,0xf1,0xd6,0xab,0x76,0xfe,
        0xb6,0x92,0xcf,0x0b,0x64,0x3d,0xbd,0xf1,0xbe,0x9b,0xc5,0x00,0x68,0x30,0xb3,0xfe,
        0xb6,0xff,0x74,0x4e,0xd2,0xc2,0xc9,0xbf,0x6c,0x59,0x0c,0xbf,0x04,0x69,0xbf,0x41,
        0x47,0xf7,0xf7,0xbc,0x95,0x35,0x3e,0x03,0xf9,0x6c,0x32,0xbc,0xfd,0x05,0x8d,0xfd,
        0x3c,0xaa,0xa3,0xe8,0xa9,0x9f,0x9d,0xeb,0x50,0xf3,0xaf,0x57,0xad,0xf6,0x22,0xaa,
        0x5e,0x39,0x0f,0x7d,0xf7,0xa6,0x92,0x96,0xa7,0x55,0x3d,0xc1,0x0a,0xa3,0x1f,0x6b,
        0x14,0xf9,0x70,0x1a,0xe3,0x5f,0xe2,0x8c,0x44,0x0a,0xdf,0x4d,0x4e,0xa9,0xc0,0x26,
        0x47,0x43,0x87,0x35,0xa4,0x1c,0x65,0xb9,0xe0,0x16,0xba,0xf4,0xae,0xbf,0x7a,0xd2,
        0x54,0x99,0x32,0xd1,0xf0,0x85,0x57,0x68,0x10,0x93,0xed,0x9c,0xbe,0x2c,0x97,0x4e,
        0x13,0x11,0x1d,0x7f,0xe3,0x94,0x4a,0x17,0xf3,0x07,0xa7,0x8b,0x4d,0x2b,0x30,0xc5
    };
    uint32_t round_keys[44];
    unsigned char got[176];
    int i;

    aes128_key_expansion(round_keys, key);
    /* 按大端把 44 个字拆回 176 字节 */
    for (i = 0; i < 44; i++) {
        got[4*i + 0] = (unsigned char)(round_keys[i] >> 24);
        got[4*i + 1] = (unsigned char)(round_keys[i] >> 16);
        got[4*i + 2] = (unsigned char)(round_keys[i] >> 8);
        got[4*i + 3] = (unsigned char)(round_keys[i]);
    }
    if (memcmp(got, exp, 176) != 0) {
        printf("FAIL key_expansion:\n");
        for (i = 0; i < 176; i++)
            if (got[i] != exp[i])
                printf("  byte %3d (r%d): got 0x%02x want 0x%02x\n",
                       i, i / 16, got[i], exp[i]);
        return 1;
    }
    printf("PASS key_expansion\n");
    return 0;
}

static int test_shift_rows(void)
{
    static const unsigned char in[16]  = { 0x63, 0xca, 0xb7, 0x04, 0x09, 0x53, 0xd0, 0x51,
                                            0xcd, 0x60, 0xe0, 0xe7, 0xba, 0x70, 0xe1, 0x8c };
    static const unsigned char exp[16] = { 0x63, 0x53, 0xe0, 0x8c, 0x09, 0x60, 0xe1, 0x04,
                                            0xcd, 0x70, 0xb7, 0x51, 0xba, 0xca, 0xd0, 0xe7 };
    unsigned char state[16];
    memcpy(state, in, 16);
    aes128_shift_rows(state);
    if (memcmp(state, exp, 16) != 0) {
        printf("FAIL shift_rows:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", state[i], exp[i],
                   (state[i] != exp[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS shift_rows\n");
    return 0;
}

static int test_inv_shift_rows(void)
{
    static const unsigned char in[16]  = { 0x7a, 0xd5, 0xfd, 0xa7, 0x89, 0xef, 0x4e, 0x27,
                                            0x2b, 0xca, 0x10, 0x0b, 0x3d, 0x9f, 0xf5, 0x9f };
    static const unsigned char exp[16] = { 0x7a, 0x9f, 0x10, 0x27, 0x89, 0xd5, 0xf5, 0x0b,
                                            0x2b, 0xef, 0xfd, 0x9f, 0x3d, 0xca, 0x4e, 0xa7 };
    unsigned char state[16];
    memcpy(state, in, 16);
    aes128_inv_shift_rows(state);
    if (memcmp(state, exp, 16) != 0) {
        printf("FAIL inv_shift_rows:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", state[i], exp[i],
                   (state[i] != exp[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS inv_shift_rows\n");
    return 0;
}

static int test_mix_columns(void)
{
    static const unsigned char in[16]  = { 0x63, 0x53, 0xe0, 0x8c, 0x09, 0x60, 0xe1, 0x04,
                                            0xcd, 0x70, 0xb7, 0x51, 0xba, 0xca, 0xd0, 0xe7 };
    static const unsigned char exp[16] = { 0x5f, 0x72, 0x64, 0x15, 0x57, 0xf5, 0xbc, 0x92,
                                            0xf7, 0xbe, 0x3b, 0x29, 0x1d, 0xb9, 0xf9, 0x1a };
    unsigned char state[16];
    memcpy(state, in, 16);
    aes128_mix_columns(state);
    if (memcmp(state, exp, 16) != 0) {
        printf("FAIL mix_columns:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", state[i], exp[i],
                   (state[i] != exp[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS mix_columns\n");
    return 0;
}

static int test_inv_mix_columns(void)
{
    static const unsigned char in[16]  = { 0xbd, 0x6e, 0x7c, 0x3d, 0xf2, 0xb5, 0x77, 0x9e,
                                            0x0b, 0x61, 0x21, 0x6e, 0x8b, 0x10, 0xb6, 0x89 };
    static const unsigned char exp[16] = { 0x47, 0x73, 0xb9, 0x1f, 0xf7, 0x2f, 0x35, 0x43,
                                            0x61, 0xcb, 0x01, 0x8e, 0xa1, 0xe6, 0xcf, 0x2c };
    unsigned char state[16];
    memcpy(state, in, 16);
    aes128_inv_mix_columns(state);
    if (memcmp(state, exp, 16) != 0) {
        printf("FAIL inv_mix_columns:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", state[i], exp[i],
                   (state[i] != exp[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS inv_mix_columns\n");
    return 0;
}

static int test_encrypt(void)
{
    static const unsigned char key[16] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                                           0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
    static const unsigned char pt[16]  = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                           0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff };
    static const unsigned char exp[16] = { 0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
                                           0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a };
    unsigned char out[16];
    aes128_encrypt(out, pt, key);
    if (memcmp(out, exp, 16) != 0) {
        printf("FAIL encrypt:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", out[i], exp[i],
                   (out[i] != exp[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS encrypt\n");
    return 0;
}

static int test_decrypt(void)
{
    static const unsigned char key[16] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                                           0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
    static const unsigned char ct[16]  = { 0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
                                           0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a };
    static const unsigned char exp[16] = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                           0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff };
    unsigned char out[16];
    aes128_decrypt(out, ct, key);
    if (memcmp(out, exp, 16) != 0) {
        printf("FAIL decrypt:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", out[i], exp[i],
                   (out[i] != exp[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS decrypt\n");
    return 0;
}

static int test_roundtrip(void)
{
    static const unsigned char key[16] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                                           0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
    static const unsigned char pt[16]  = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                           0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff };
    unsigned char ct[16], back[16];
    aes128_encrypt(ct, pt, key);
    aes128_decrypt(back, ct, key);
    if (memcmp(back, pt, 16) != 0) {
        printf("FAIL roundtrip:\n");
        for (int i = 0; i < 16; i++)
            printf("  got 0x%02x, want 0x%02x%s\n", back[i], pt[i],
                   (back[i] != pt[i]) ? "  <-- mismatch" : "");
        return 1;
    }
    printf("PASS roundtrip\n");
    return 0;
}

int main(void)
{
    int fails = 0;
    fails += test_sub_bytes();
    fails += test_inv_sub_bytes();
    fails += test_add_round_key();
    fails += test_shift_rows();
    fails += test_inv_shift_rows();
    fails += test_mix_columns();
    fails += test_inv_mix_columns();
    fails += test_key_expansion();
    fails += test_encrypt();
    fails += test_decrypt();
    fails += test_roundtrip();
    printf("%d test(s) failed\n", fails);
    return fails;
}
