#ifndef HAMMING_H
#define HAMMING_H

#include <stddef.h>

/*
 * 计算两个等长字节串的汉明距离：相同位置上比特不同的个数。
 * 只读 a、b 的前 len 个字节，不依赖 '\0'，可处理二进制数据和内嵌 '\0'。
 * 调用者负责保证 a、b 都至少有 len 个字节。
 */
size_t hamming_distance(const unsigned char *a, const unsigned char *b, size_t len);

#endif
