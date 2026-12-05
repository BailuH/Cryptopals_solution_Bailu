#include <stdio.h>
#include <stdint.h>
#include <hex.h>
#include <string.h>
#include <english_rating.h>

#define CIPHERTEXT "1b37373331363f78151b7f2b783431333d78397828372d363c78373e783a393b3736"

int main(){
    uint8_t buffer[100];
    size_t i,len_bytes = hex2bytes(CIPHERTEXT,buffer);
    unsigned char plaintext[201],best_text[201];
    FILE *fp;
    fp = fopen("s1-c3/穷举过程.txt","w");
    int key,best_key = 0; // 踩坑：这里不能写 uint8_t, 否则下面循环到255之后再加1会直接回到0，使得下面key的循环成为死循环。
    double best_scores = -1e9,scores;
    
    for(key = 0; key <= 255; key++){
        for(i = 0; i<len_bytes; i++){
            plaintext[i] = key ^ buffer[i];
        }
        plaintext[i] = '\0'; // ! 易忘：补充字符串结束符
        fprintf(fp, "Key %d:%s\n", key, plaintext);
        scores = english_rating(plaintext, len_bytes);
        if(scores > best_scores){
            best_scores = scores;
            best_key = key;
            memcpy(best_text, plaintext, len_bytes + 1);
        }
    }
    printf("最佳的密钥是：%d，明文：%s，分数：%f\n",best_key,best_text,best_scores);
    fclose(fp);
    return 0;
}