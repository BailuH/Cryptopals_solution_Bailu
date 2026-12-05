#ifndef ENGLISH_RATING_H
#define ENGLISH_RATING_H

#include <stddef.h>

/*
 * 给一段字节流打"像英文"的分数：
 * 逐字节查权重表求和，分数越高越像英文。
 * 只读 len 个字节，不依赖 '\0' 结束符（候选明文可能含内嵌 '\0'）。
 */
double english_rating(const unsigned char *text, size_t len);

#endif
