#include "base64.h"
#include <aes128_algorithm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MODE_ECB 0
#define MODE_CBC 1

// 统计密文中有多少个块能在后面找到完全相同的另一块
static size_t count_repeated_blocks(const unsigned char *data, size_t len){
    size_t nblocks = len / AES128_BLOCK_LEN;
    size_t repeats = 0;
    size_t i, j;

    for (i = 0; i < nblocks; i++) {
        for (j = i + 1; j < nblocks; j++) {
            if (memcmp(data + i * AES128_BLOCK_LEN,
                       data + j * AES128_BLOCK_LEN,
                       AES128_BLOCK_LEN) == 0) {
                repeats++;
                break;
            }
        }
    }
    return repeats;
}

int main(){
    FILE *fp = fopen("s2-c3/密文本（base64编码）.txt", "r");
    if (fp == NULL) {
        printf("读取文件失败，程序已退出！\n");
        exit(1);
    }

    char line[2500];
    unsigned char cipher[1800];

    // 跳过第一行说明
    if (fgets(line, sizeof(line), fp) == NULL) {
        printf("文件为空，程序已退出！\n");
        fclose(fp);
        exit(1);
    }

    size_t count = 0, correct = 0;
    size_t ecb_count = 0, ecb_correct = 0;
    size_t cbc_count = 0, cbc_correct = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        size_t idx;
        int true_mode;
        char *colon = strchr(line, ':');
        if (colon == NULL)
            continue;
        char *b64 = colon + 1;
        char *left_bracket = strchr(b64, '[');
        if (left_bracket == NULL)
            continue;
        if (sscanf(line, "cipher %zu:", &idx) != 1)
            continue;
        if (sscanf(left_bracket, "[work mode:%d]", &true_mode) != 1)
            continue;
        *left_bracket = '\0';          // 截断出纯 base64 字符串

        size_t len_bytes = b642bytes(b64, cipher);
        if (len_bytes % AES128_BLOCK_LEN != 0) {
            printf("第 %zu 条密文字节数不是16的倍数，程序已退出！\n", idx);
            fclose(fp);
            exit(1);
        }

        size_t repeats = count_repeated_blocks(cipher, len_bytes);
        int guess_mode = (repeats > 0) ? MODE_ECB : MODE_CBC;

        count++;
        if (true_mode == MODE_ECB)
            ecb_count++;
        else
            cbc_count++;

        if (guess_mode == true_mode) {
            correct++;
            if (true_mode == MODE_ECB)
                ecb_correct++;
            else
                cbc_correct++;
        }
        else {
            printf("第 %zu 条判错：真实=%s, 猜测=%s, 重复块=%zu\n",
                   idx,
                   true_mode == MODE_ECB ? "ECB" : "CBC",
                   guess_mode == MODE_ECB ? "ECB" : "CBC",
                   repeats);
        }
    }

    fclose(fp);

    printf("共检测 %zu 条密文\n", count);
    printf("真实 ECB：%zu 条，判对 %zu 条\n", ecb_count, ecb_correct);
    printf("真实 CBC：%zu 条，判对 %zu 条\n", cbc_count, cbc_correct);
    printf("总正确率：%zu/%zu = %.2f%%\n",
           correct, count,
           count > 0 ? 100.0 * (double)correct / (double)count : 0.0);

    return 0;
}
