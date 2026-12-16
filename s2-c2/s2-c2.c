#include "base64.h"
#include "pkcs7.h"
#include <stdio.h>
#include <stdlib.h>
#include <aes128_algorithm.h>

#define KEY "YELLOW SUBMARINE"

int main(){
    FILE *fp1, *fp2;
    int c;
    fp1 = fopen("s2-c2/10.txt", "r");
    fp2 = fopen("s2-c2/明文.txt", "w");
    if (fp1 == NULL) {
        printf("读取文件失败，程序已退出！\n");
        exit(1);
    }
    // 开个4000字节的数组装原始数据(原文件大小为3.81KB)
    char ciphertext[4000];
    size_t o = 0;
    while ((c = fgetc(fp1)) != EOF) {
        if (c != '\n') {
            ciphertext[o++] = c;
        }
    }
    ciphertext[o] = '\0'; // 不要忘记补字符串结束符（base64字符串可以用）

    unsigned char buffer[3000];
    size_t len_bytes = b642bytes(ciphertext, buffer);

    // 校验一下密文字节数组是不是16的整数倍
    if (len_bytes % 16 != 0) {
        printf("原始密文字节数组非16整数倍，程序已退出！\n");
        exit(1);
    }
    unsigned char IV[16] = {0x00};
    unsigned char result[3000];
    aes128_cbc_decrypt(result, buffer, len_bytes, KEY, IV);
    // 解填充
    size_t len_result = pkcs7_unpad(result, len_bytes, AES128_BLOCK_LEN);
    fprintf(fp2, "明文：\n");
    fwrite(result, sizeof(unsigned char), len_result, fp2);

    fclose(fp1);
    fclose(fp2);

    return 0;
}