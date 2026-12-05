#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <hex.h>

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
