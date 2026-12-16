#include <stdlib.h>
#include <stdio.h>
#include <aes128.h>
#include <base64.h>
#include <aes128_algorithm.h>
#include <pkcs7.h>

#define KEY "YELLOW SUBMARINE"

int main(){
    FILE *fp1, *fp2;
    int c;
    fp1 = fopen("s1-c7/7.txt","r");
    fp2 = fopen("s1-c7/明文.txt", "w");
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

    uint8_t buffer[3000];
    size_t len_bytes = b642bytes(ciphertext, buffer);

    if ((len_bytes % 16) != 0) {
        printf("密文字节长非16的倍数，程序已退出！\n");
        exit(1);
    }
    aes128_ecb_decrypt(buffer, buffer, len_bytes, KEY);
    len_bytes = pkcs7_unpad(buffer, len_bytes, AES128_BLOCK_LEN);
    buffer[len_bytes] = '\0';
    fprintf(fp2, "明文：\n%s",(char*)buffer);

    fclose(fp1);
    fclose(fp2);
    return 0;
}