#include "hamming.h"
#include <stdint.h>
#include <stdio.h>
#include <base64.h>
#include <stdlib.h>

struct keysize_score {
    unsigned keysize;
    double score;
};

static int cmp_keysize_score(const void *a, const void *b){
    const struct keysize_score *pa = a, *pb = b;
    if (pa->score < pb->score) return -1;
    if (pa->score > pb->score) return 1;
    // 如果分数相同就按照key小的优先
    return (pa->keysize > pb->keysize) - (pa->keysize < pb->keysize);
}
// 这段代码只为了确认 KEYSIZE 的大小
int main(){
    // 先读文件，将base64 转为 字节数组
    FILE *fp1, *fp2, *fp3, *fp4;
    int c; // 因为要判EOF（-1），所以这里不能用char
    fp1 = fopen("s1-c6/6.txt", "r");
    if(fp1 == NULL){
        printf("打开文件失败，程序已退出！\n");
        exit(1);
    }
    fp2 = fopen("s1-c6/穷举密钥长度.txt", "w");
    fp3 = fopen("s1-c6/穷举的密钥候选（排序）.txt", "w");
    fp4 = fopen("s1-c6/6.bin", "wb");
    char text[4000];
    size_t o = 0;
    while((c = fgetc(fp1)) != EOF){
        if(c != '\n')
            text[o++] = (char)c; 
    }
    text[o] = '\0'; // 补上字符串结束符

    uint8_t buffer[3000];
    size_t len_bytes = b642bytes(text, buffer);
    
    struct keysize_score ks[39];
    // 循环：计算前4个块的平均归一化的汉明距离
    int keysize, i = 0;
    unsigned char *block1, *block2, *block3, *block4;
    for(keysize = 2; keysize <= 40; keysize++){
        block1 = buffer;
        block2 = buffer + keysize;
        block3 = buffer + (2 * keysize);
        block4 = buffer + (3 * keysize);
        ks[i].keysize = keysize;
        ks[i].score = ((double)hamming_distance(block1, block2, keysize) + 
                    (double)hamming_distance(block1, block3, keysize) + 
                    (double)hamming_distance(block1, block4, keysize))/ (keysize * 3);
        fprintf(fp2,"KEYSIZE %d: the hamming distance(normalized) is %f\n",keysize, ks[i++].score);
    }
    // 排序一下穷举计算出的 (keysize, score) 对
    qsort(ks, 39, sizeof(struct keysize_score), cmp_keysize_score);
    for (i = 0; i < 39; i++){
        fprintf(fp3, "KEYSIZE %d: the hamming distance(normalized) is %f\n",ks[i].keysize, ks[i].score);
    }
    printf("最可能的密钥长度：%d，对应的汉明距离为%f",ks[0].keysize, ks[0].score);
    // 将处理好的字节数组存入文件，供pt2的代码使用
    fwrite(buffer, sizeof(uint8_t), len_bytes, fp4);
    fclose(fp1);
    fclose(fp2);
    fclose(fp3);
    fclose(fp4);
    return 0;
}