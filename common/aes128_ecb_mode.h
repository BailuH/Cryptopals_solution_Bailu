#ifndef AES128_ECB_MODE_H
#define AES128_ECB_MODE_H

#include <stddef.h>

# define AES128_BLOCK_LEN 16

void aes128_ecb_decrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key);

#endif