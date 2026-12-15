#include "hex.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>




int main(){
    FILE *fp1,*fp2;
    fp1 = fopen("s1-c8/8.txt", "r");
    fp2 = fopen("s1-c8/统计重复块.txt", "w");

    if (fp1 == NULL) {
        printf("打开文件失败，程序已退出！\n");
        exit(1);
    }
    // 每行只有320个hex字符，开400足以
    char line_hex[400];
    unsigned char buffer[200];
    size_t len_bytes, n_line = 1, best_n_line;
    int best_count = -1;
    while (fgets(line_hex, sizeof(line_hex) , fp1) != NULL) {
        line_hex[strcspn(line_hex, "\n")] = '\0';
        len_bytes = hex2bytes(line_hex, buffer);
        // 检查密文长度是否是分块的倍数（其实这里并不知道密钥多长，因此也不知道分块多长，但是题目提示了是16字节，所以这里直接写了）
        if((len_bytes % 16) != 0){
            printf("密文不符合长度要求，非整数倍块长，程序已退出！\n");
            exit(1);
        }
        unsigned char *ptr1, *ptr2;
        size_t off1, off2;
        int count = 0;
        for (off1 = 0; off1 < len_bytes; off1+=16) {
            ptr1 = &buffer[off1];
            for(off2 = off1 + 16; off2 < len_bytes; off2+=16){
                ptr2 = &buffer[off2];
                count += (memcmp(ptr1, ptr2, 16) == 0);
            }
        }
        fprintf(fp2, "line %zu's duplicate count is %d\n",n_line,count);
        if (count > best_count) {
            best_count = count;
            best_n_line = n_line;
        }
        n_line++;
    }
    printf("the encrypted line is line %zu, it has %d duplicate block.\n", best_n_line, best_count);
    return 0;
}