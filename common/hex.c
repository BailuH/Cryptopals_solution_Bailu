#include "hex.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 工具函数：将单个十六进制的字符解码为半个字节
static uint8_t hex_decode_ch(char c){
    uint8_t output = 0;
    if((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')){
        if(c >= '0' && c <= '9') output = c-'0';
        if(c >= 'a' && c <= 'f') output = c-'a'+10;
        if(c >= 'A' && c <= 'F') output = c-'A'+10;
    }
    else{
        printf("存在非法hex字符，已退出！\n");
        exit(1);
    }

    return output;
}

// 工具函数：将16进制字符串转为字节数组，返回数组的字节数
size_t hex2bytes(const char *input, uint8_t *output){
    size_t len_input = strlen(input);
    size_t i;
    char *buffer;
    if(len_input % 2 != 0){
        buffer = (char *)malloc((len_input + 2) * sizeof(char));
        if(buffer == NULL){
            puts("内存分配失败！");
            exit(1);
        }
        buffer[0] = '0';
        for(i=1;i<len_input+1;i++){
            buffer[i] = input[i-1];
        }
        buffer[i] = '\0';
        len_input = len_input + 1;
    }
    else{
        buffer = malloc(len_input + 1);
        if(buffer == NULL){
            puts("内存分配失败！");
            exit(1);
        }
        strcpy(buffer,input);
    }

    uint8_t high_nibble,low_nibble;
    for(i=0; 2*i<len_input; i++){
        high_nibble = hex_decode_ch(buffer[2*i]);
        low_nibble = hex_decode_ch(buffer[2*i+1]);
        output[i] = (high_nibble << 4) | low_nibble;
    }
    free(buffer);
    size_t len_output = len_input / 2;
    return len_output;
}

// 工具函数：将字节数组转为16进制字符串，返回字符串长度
size_t bytes2hex(const uint8_t *input, size_t len_input, char *output){
    unsigned char high_nibble,low_nibble;
    size_t i;
    for(i = 0; i<len_input; i++){
        high_nibble = (input[i] >> 4) & (0x0f);
        low_nibble = input[i] & (0x0f);
        if (high_nibble < 10){
            high_nibble = '0' + high_nibble;
        }
        else {
            high_nibble = 'a' + high_nibble - 10;
        }
        if (low_nibble < 10){
            low_nibble = '0' + low_nibble;
        }
        else {
            low_nibble = 'a' + low_nibble - 10;
        }
        output[2*i] = high_nibble;
        output[2*i+1] = low_nibble;
    }
    return 2*len_input;
}
