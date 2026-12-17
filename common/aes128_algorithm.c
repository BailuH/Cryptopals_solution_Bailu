#include "aes128_algorithm.h"
#include <aes128.h>
#include <assert.h>
#include <string.h>


void aes128_ecb_decrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key){
    size_t off;
    for (off = 0; off < len; off += AES128_BLOCK_LEN) {
        aes128_decrypt(out + off, in + off, key);
    }
}

void aes128_ecb_encrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key){
    size_t off;
    for (off = 0; off < len; off += AES128_BLOCK_LEN) {
        aes128_encrypt(out + off, in + off, key);
    }
}

void aes128_cbc_encrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key, const unsigned char *vector_init){
    // 分块填充（padding）交给调用者
    assert(len % AES128_BLOCK_LEN == 0);
    size_t off, i;
    unsigned char temp[AES128_BLOCK_LEN];
    memcpy(temp, vector_init, AES128_BLOCK_LEN);
    for (off = 0; off < len; off += AES128_BLOCK_LEN) {
        for (i = 0; i < AES128_BLOCK_LEN; i++) {
            temp[i] = temp[i] ^ (in+off)[i];
        }
        aes128_encrypt(out + off, temp, key);
        memcpy(temp, (out + off), AES128_BLOCK_LEN);
    }
}

void aes128_cbc_decrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key, const unsigned char *vector_init){
    size_t off, i;
    unsigned char temp[AES128_BLOCK_LEN];
    memcpy(temp, vector_init, AES128_BLOCK_LEN);
    for (off = 0; off < len; off += AES128_BLOCK_LEN) {
        aes128_decrypt(out + off, in + off, key);
        for (i = 0; i < AES128_BLOCK_LEN; i++) {
            (out+off)[i] = (out+off)[i] ^ temp[i];
        }
        memcpy(temp, in+off, AES128_BLOCK_LEN);
    }
}