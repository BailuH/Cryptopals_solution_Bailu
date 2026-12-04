#include "base64.h"

static const char b64_table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

void bytes2b64(uint8_t* data, size_t len, char* out){
    size_t i = 0, o = 0;

    while(i+3 <= len){
        uint32_t v = ((uint32_t)data[i] << 16) |
                     ((uint32_t)data[i+1] << 8) |
                     ((uint32_t)data[i+2]);

        out[o++] = b64_table[v >> 18 & 0x3f];
        out[o++] = b64_table[v >> 12 & 0x3f];
        out[o++] = b64_table[v >> 6 & 0x3f];
        out[o++] = b64_table[v & 0x3f];

        i = i + 3;
    }

    size_t remains = len - i;

    if(remains == 2){
        uint32_t v = ((uint32_t)data[i] << 10) |
                     ((uint32_t)data[i+1] << 2) |
                     ((uint32_t) 0x00);
        out[o++] = b64_table[v >> 12 & 0x3f];
        out[o++] = b64_table[v >> 6 & 0x3f];
        out[o++] = b64_table[v & 0x3f];
        out[o++] = '=';
    }
    else if(remains == 1){
        uint32_t v = ((uint32_t)data[i] << 4) |
                     ((uint32_t) 0x00);
        out[o++] = b64_table[v >> 6 & 0x3f];
        out[o++] = b64_table[v & 0x3f];
        out[o++] = '=';
        out[o++] = '=';
    }
}
