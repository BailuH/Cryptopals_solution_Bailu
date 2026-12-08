#include "pkcs7.h"
#include <stdint.h>
#include <stdio.h>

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

