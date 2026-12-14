#include "aes128_ecb_mode.h"
#include <aes128.h>


void aes128_ecb_decrypt(unsigned char *out, const unsigned char *in, size_t len, const unsigned char *key){
    size_t off;
    for (off = 0; off < len; off += AES128_BLOCK_LEN) {
        aes128_decrypt(out + off, in + off, key);
    }
}