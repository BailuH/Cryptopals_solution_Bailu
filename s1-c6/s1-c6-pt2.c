#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <english_rating.h>
#include <string.h>

#define KEYSIZE 29

int main(){
    FILE *fp1, *fp2, *fp3;
    fp1 = fopen("s1-c6/6.bin","rb");
    fp2 = fopen("s1-c6/穷举密钥的过程.txt", "w");
    fp3 = fopen("s1-c6/明文与密钥.txt", "w");
    if (fp1 == NULL){
        printf("打开文件失败，程序已退出！\n");
        exit(1);
    }
    uint8_t buffer[3000];
    uint8_t block[3000 / KEYSIZE + 1], cand[3000 / KEYSIZE + 1], best_cand[3000 / KEYSIZE + 1];
    size_t len_bytes = fread(buffer, sizeof(uint8_t), 3000, fp1);
    size_t len_block;
    // 将缓冲区存储的字节数组以 KEYSIZE 为大小分组
    size_t i, j, o, round;
    int key,best_key;
    double score,best_score;
    char keys[KEYSIZE+1];
    uint8_t plaintext[3000];

    fprintf(fp2, "==== assuming the keysize is %d ====\n", KEYSIZE);
    for(round = 0; round < KEYSIZE; round++){
        fprintf(fp2, "ROUND %zu:\n", round + 1);
        o = 0;
        for (i = round; i < len_bytes; i = i + KEYSIZE){
            block[o++] = buffer[i];
        }
        len_block = o;
        best_score = -1e9;
        // 开始穷举每一轮的密钥
        for (key = 0; key <= 255; key++){
            for(o = 0; o < len_block; o++){
                cand[o] = block[o] ^ key;
            }
            cand[o] = '\0';
            score = english_rating(cand, len_block);
            if (score > best_score){
                best_score = score;
                best_key = key;
                memcpy(best_cand, cand, len_block + 1);
            }
        }
        keys[round] = best_key;
        j = round;
        for(o = 0; o < len_block; o++){
            plaintext[j] = best_cand[o];
            j = j + KEYSIZE;
        }
        fprintf(fp2, "最佳的密钥是 %d,明文：%s,分数：%f\n", best_key, best_cand, best_score);
    }
    keys[KEYSIZE] = '\0';
    
    fprintf(fp3,"KEY: %s \n 明文：", keys);
    fwrite(plaintext, sizeof(uint8_t), len_bytes, fp3);
    printf("已经解出明文与密钥，见文件\n");

    fclose(fp1);
    fclose(fp2);
    fclose(fp3);
    return 0;
}