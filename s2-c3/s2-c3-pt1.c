#include "base64.h"
#include "pkcs7.h"
#include <stdio.h>
#include <random_key.h>
#include <aes128_algorithm.h>
#include <stdlib.h>
#include <sys/random.h>
#include <string.h>
#include <time.h>

#define MODE_ECB 0
#define MODE_CBC 1

// oracle n.神谕 这里可以翻译作“预言机”，表示接下来写的这个函数是在模拟一个“黑盒”过程
size_t encryption_oracle(const unsigned char *input, size_t input_len, unsigned char *output, int *out_mode){
    *out_mode = rand() % 2;
    // 明文的首尾随机填充 5~10个字节
    size_t pre = 5 + (rand() % 6);
    size_t post = 5 + (rand() % 6);
    unsigned char *plaintext;
    // 这个地方多分配一个分组的长度，是为了给后续填充留位置
    plaintext = (unsigned char*)malloc(pre + post + input_len + AES128_BLOCK_LEN);
    if (plaintext == NULL) {
        printf("内存分配失败，程序已退出！\n");
        exit(1);
    }
    getrandom(plaintext, pre, 0);                          // 前缀随机字节
    memcpy(plaintext + pre, input, input_len);                      // 明文
    getrandom(plaintext + pre + input_len, post, 0);       // 后缀随机字节

    // 分组填充
    size_t len_bytes = pkcs7_pad(plaintext, pre + post + input_len, AES128_BLOCK_LEN);

    // 产生一个随机密钥
    unsigned char key[AES128_BLOCK_LEN];
    generate_aes_key(key, AES128_BLOCK_LEN);

    if (*out_mode == MODE_ECB) {
        aes128_ecb_encrypt(output, plaintext, len_bytes, key);
    }
    else {
        // 产生一个随机初始向量（CBC模式使用）
        unsigned char IV[AES128_BLOCK_LEN];
        getrandom(IV, AES128_BLOCK_LEN, 0);
        aes128_cbc_encrypt(output, plaintext, len_bytes, key, IV);
    }

    free(plaintext);
    return len_bytes;
}

int main(){
    int c, out_mode;
    FILE *fp1, *fp2;
    srand((unsigned)time(NULL));
    fp1 = fopen("s2-c3/明文输入.txt", "rb");
    if (fp1 == NULL) {
        printf("读取文件失败，程序已退出！\n");
        exit(1);
    }
    fp2 = fopen("s2-c3/密文本（base64编码）.txt", "w");

    fprintf(fp2, "以下记录了密文本每一条密文对应的加密模式（1=CBC, 0=ECB）\n");

    // 准备1500字节存明文（原文件大小为1.05KB）
    unsigned char plaintext[1500], cipher[1800];
    char cipher_hex[2400] = {0x00};
    size_t i = 0;
    c = fgetc(fp1);
    while (c != EOF) {
        if (i >= sizeof(plaintext)) {
            printf("文件超过缓冲区大小，换用更大的缓冲区，程序已退出！\n");
            exit(1);
        }
        plaintext[i++] = c;
        c = fgetc(fp1);
    }
    size_t len_input = i; // 得出原始输入长度
    size_t len_cipher;
    for (i = 0; i < 100; i++) {
        len_cipher = encryption_oracle(plaintext, len_input, cipher, &out_mode);
        size_t b64_len = bytes2b64(cipher, len_cipher, cipher_hex);
        cipher_hex[b64_len] = '\0';
        fprintf(fp2, "cipher %zu:%s[work mode:%d]\n", i+1, cipher_hex, out_mode);
    }
    fclose(fp1);
    fclose(fp2);
    return 0;
}