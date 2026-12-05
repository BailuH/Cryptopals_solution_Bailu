#include "hex.h"
#include <stdio.h>
#include <english_rating.h>
#include <string.h>
#include <stdint.h>

int main(){
    FILE *fp1, *fp2, *fp3;
    char line[100];
    uint8_t buffer[50];
    size_t len_bytes;
    fp1 = fopen("s1-c4/4.txt", "r");
    fp2 = fopen("s1-c4/4_decode.txt", "w");
    fp3 = fopen("s1-c4/4_guess.txt", "w");
    int i = 1,best_line = -1;
    int key, best_key, best_line_key;
    unsigned char line_guess[50], best_guess[50], best_line_guess[50];
    double scores,best_scores,best_line_scores;
    size_t j;
    // 全局循环比较分数找到真正被加密的消息
    best_line_scores = -1e9;
    best_line_key = -1;

    // fgets() 函数的返回值为空可以用于判别是否读到EOF，sizeof(<数组名>)可以读到数组大小，而非地址大小
    while (fgets(line,sizeof(line),fp1) != NULL) {
        // 这一行是用'\0'去代替'\n'，其实后面紧跟着还有一个fgets函数自己补的'\0'【也就是这行后面有两个'\0'】
        line[strcspn(line, "\n")] = '\0';
        // 先将解码的结果写入一个文件，方便验证
        len_bytes = hex2bytes(line, buffer);
        buffer[len_bytes] = '\0';
        fprintf(fp2, "line %d: %s\n",i, buffer);

        // 每一行都要初始化分数
        best_scores = -1e9;
        best_key = -1;
        for(key = 0; key <= 255; key++){
            for(j = 0; j<len_bytes; j++){
                line_guess[j] = key ^ buffer[j];
            }
            line_guess[j] = '\0';
            scores = english_rating(line_guess, len_bytes);
            // 更新行级最优解
            if(scores > best_scores){
                best_scores = scores;
                best_key = key;
                // +1 是为了连着 '\0' 一起拷贝过来
                memcpy(best_guess, line_guess, len_bytes+1);
            }
        }
        // 更新全局最优解
        if (best_scores > best_line_scores){
            best_line_scores = best_scores;
            memcpy(best_line_guess, best_guess, len_bytes + 1);
            best_line_key = best_key;
            best_line = i;
        }
        fprintf(fp3, "line %d's best guess: %s(Key:%d, Scores:%f)\n",
                i, best_guess, best_key,best_scores);



        i++;
    }
    printf("唯一被加密的行：line %d: %s(Key:%d, Scores:%f)\n",
        best_line, best_line_guess, best_line_key,best_line_scores);
    fclose(fp1);
    fclose(fp2);
    fclose(fp3);
    return 0;
}