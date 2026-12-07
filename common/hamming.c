#include "hamming.h"

#ifdef HAMMING_TEST
#include <stdio.h>
#endif

/*
 * 逐字节异或，再统计结果中 1 的个数。
 * 输入是无符号字符：结果 >= 0，右移不会发生符号扩展。
 * 用下标而不是 p1/p2 前移，ch1/ch2 始终指向首元素，也就不需要另存“数组头”。
 */
size_t hamming_distance(const unsigned char *ch1, const unsigned char *ch2, size_t len){
    size_t distance = 0;
    size_t i;
    int j;
    unsigned char tmp;

    for(i = 0; i < len; i++){
        tmp = ch1[i] ^ ch2[i];
        for(j = 0; j < 8; j++){
            if(((tmp >> j) & 1u) == 1){
                distance++;
            }
        }
    }
    return distance;
}

#ifdef HAMMING_TEST
int main(void){
    unsigned char ch1[] = "this is a test";
    unsigned char ch2[] = "wokka wokka!!!";
    size_t distance = hamming_distance(ch1, ch2, 14);

    printf("%zu\n", distance);
    return distance == 37 ? 0 : 1;
}
#endif
