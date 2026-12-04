#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

// 工具函数：将单个十六进制的字符解码为半个字节
uint8_t hex_decode_ch(char c){
    uint8_t output = 0; // 初始化变量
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
    // 虽然这里的i是遍历变量，由于边界条件是与字节数（size_t类型）比较，再确认i非负的情况下，可以改为size_t
    size_t i;
    /* 对输入的字符串做一个校验:
    1.其范围必须落在0~9，a~f，A~F共22个字符内，否则报错退出
    这个校验封装在 hex_decode_ch()内部
    2.输入的十六进制字符串必须是偶数,如果是奇数，就补一个前导0
    */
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
        high_nibble = (input[i] >> 4) & (0b00001111);
        low_nibble = input[i] & (0b00001111);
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

int main(){
    FILE *fp1, *fp2, *fp3;
    fp1 = fopen("string1.txt", "r");
    fp2 = fopen("string2.txt", "r");
    fp3 = fopen("result.txt", "w");
    if(fp1 == NULL || fp2 == NULL || fp3 == NULL){
        printf("打开文件失败!程序已退出。\n");
        exit(1);
    }
    char tmp[100];
    int ch; // 暂存读取的字符，由于可能会读到EOF，所以类型为int
    size_t i = 0;
    uint8_t buffer1[50],buffer2[50],result[50];

    ch = getc(fp1);
    while(ch != EOF){
        tmp[i] = ch;
        ch = getc(fp1);
        i++;
    }
    tmp[i] = '\0';  // 易忘！临时的字节数组需要写上终止符，方便判断字符长度
    size_t len_bytes = hex2bytes(tmp, buffer1);

    i = 0;
    ch = getc(fp2);
    while(ch != EOF){
        tmp[i] = ch;
        ch = getc(fp2);
        i++;
    }
    tmp[i] = '\0';

    if(len_bytes == hex2bytes(tmp,buffer2)){
        for(i = 0; i< len_bytes; i++){
            result[i] = buffer1[i] ^ buffer2[i];
        }
        fwrite(tmp,sizeof(char),bytes2hex(result, len_bytes, tmp), fp3);
    }
    else{
        printf("两段输入长度不相等！\n");
        exit(1);
    }
    fclose(fp1);
    fclose(fp2);
    fclose(fp3);
    return 0;
}