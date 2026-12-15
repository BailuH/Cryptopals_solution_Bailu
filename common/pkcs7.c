#include "pkcs7.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// 给message进行 pkcs#7 的分组填充，注意是原地修改，返回的填充后的消息总长
size_t pkcs7_pad(unsigned char *message, size_t len_message, size_t len_block){
    // 需要校验一下块长合法
    if(len_block == 0 || len_block > 255){
        printf("所要求的填充分组长度非法，正确的范围应当是1~255，请检查！\n");
        return len_message; 
    }
    size_t pad = len_block - (len_message % len_block);
    size_t i;
    for(i = 0; i < pad; i++){
        message[len_message + i] = (uint8_t)pad;
    }
    return pad + len_message;
}

// 解填充，不对原始字节进行修改，只是返回去填充后的消息长度
size_t pkcs7_unpad(const unsigned char *message, unsigned int input_len, size_t len_block){
    size_t padlen = message[input_len - 1];
    if (padlen == 0 || padlen > len_block) {
        printf("目前的填充是非法的，长度超过块长或者未填充，程序已退出！\n");
        exit(1);
    }
    size_t i;
    for (i = 1; i < padlen; i++) {
        if (message[input_len - 1 - i] != message[input_len - 1]) {
            printf("填充的字符非法，填充字符之间不相同，程序已退出！\n");
            exit(1);
        }
    }
    return input_len - padlen;
}

