#include "base64.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static const char b64_table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

size_t bytes2b64(uint8_t* data, size_t len, char* out){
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
    return o;
}

// 将单个base64字符映射到4字节(低6位)
static uint32_t b64_decode_ch(char ch){
    uint32_t output = 0;
    if(('A'<=ch && ch<= 'Z') || ('a'<=ch && ch<='z') || ('0'<=ch && ch<='9') || (ch == '+' || ch == '/' || ch == '=')){
        if('A'<=ch && ch<= 'Z'){
            output = ch - 'A';
        }
        else if ('a'<=ch && ch<='z') {
            output = ch - 'a' + 26;
        }
        else if ('0'<=ch && ch<='9') {
            output = ch - '0' + 52;
        }
        else if (ch == '+') {
            output = 62;
        }
        else if (ch == '/') {
            output = 63;
        }
        else{
            output = 64; // 填充符的特殊值，必须与下文函数单独使用，不能单独使用
        }
    }
    else {
        printf("存在非法的base64字符，程序已退出！\n");
        exit(1);
    }
    return output;
}

size_t b642bytes(char *in, uint8_t *out){
    
    size_t i = 0, o = 0;
    uint32_t v;
    if(strlen(in) % 4 != 0){
        printf("输入字符长度不为4的倍数，不是正确的base64字符串，程序已退出！\n");
        exit(1);
    }
    if(in[0] == '\0'){
        printf("输入字符串为空串，请检查！\n");
        return 0;
    }
    // base64 字符串必然是4的倍数长，先处理前面的分组
    while(in[i+4] != '\0'){
        v = (b64_decode_ch(in[i]) << 18) | 
            (b64_decode_ch(in[i+1]) << 12) |
            (b64_decode_ch(in[i+2]) << 6) |
            (b64_decode_ch(in[i+3]));
        i = i + 4;
        out[o++] = (uint8_t)(v >> 16 & 0xff);
        out[o++] = (uint8_t)(v >> 8 & 0xff);
        out[o++] = (uint8_t)(v & 0xff);
    }
    // 再单独处理最后一个分组
    if(b64_decode_ch(in[i+3]) == 64){
        if(b64_decode_ch(in[i+2]) == 64){
            // 只需要拼前两个字符，输出一个字节就行
            v = (b64_decode_ch(in[i]) << 6) | 
                (b64_decode_ch(in[i+1]));
            
            out[o++] = (uint8_t)(v >> 4 & 0xff);
            return o;
        }
        // 需要拼前三个字符，输出两个字节
        v = (b64_decode_ch(in[i]) << 12) |
            (b64_decode_ch(in[i+1]) << 6) |
            (b64_decode_ch(in[i+2]));
        
        out[o++] = (uint8_t)(v >> 10 & 0xff);
        out[o++] = (uint8_t)(v >> 2 & 0xff);
    }
    else{
        v = (b64_decode_ch(in[i]) << 18) | 
            (b64_decode_ch(in[i+1]) << 12) |
            (b64_decode_ch(in[i+2]) << 6) |
            (b64_decode_ch(in[i+3]));
        out[o++] = (uint8_t)(v >> 16 & 0xff);
        out[o++] = (uint8_t)(v >> 8 & 0xff);
        out[o++] = (uint8_t)(v & 0xff);
    }
    return o;
}