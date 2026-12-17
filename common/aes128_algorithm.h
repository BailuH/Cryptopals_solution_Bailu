#ifndef AES128_ALGORITHM_H
#define AES128_ALGORITHM_H

#include <stddef.h>

# define AES128_BLOCK_LEN 16

void aes128_ecb_decrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key);
void aes128_ecb_encrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key);
void aes128_cbc_encrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key, const unsigned char *vector_init);
void aes128_cbc_decrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key, const unsigned char *vector_init);

#endif