#include "aes128.h"

/*
 * GF(2^8) 算术辅助函数。乘法在 AES 域上进行，
 * 多项式为 x^8 + x^6 + x^5 + x^3 + 1，即按 0x11B 化简。
 *
 * galois_mult_by_two(x)：    x * 2。左移 1 位；若原 bit7 为 1，再异或 0x1b。【重点理解！】
 *                            左移位代表着多项式乘法中的 *（多项式x【对应的字节就是2】），
 *                             这个异或0x1b代表着如果最高位 x^8 系数为1，那么就得异或不可约多项式 M(x)=x^8+x^4+x^3+x+1
                               这个多项式本身可以令M(x)=0，来得到x^8=x^4+x^3+x+1【恒等式，等号右边表示为字节就是0x1b】，用于化简
 * galois_mult_by_three(x)：   x * 3 = (x*2) ^ x【这是在利用上一条计算结果】
 * galois_mult_by_nine(x)：    x * 9
 * galois_mult_by_eleven(x)：  x * 11
 * galois_mult_by_thirteen(x)：x * 13
 * galois_mult_by_fourteen(x)：x * 14
 */
static unsigned char galois_mult_by_two(unsigned char val);
static unsigned char galois_mult_by_three(unsigned char val);
static unsigned char galois_mult_by_nine(unsigned char val);
static unsigned char galois_mult_by_eleven(unsigned char val);
static unsigned char galois_mult_by_thirteen(unsigned char val);
static unsigned char galois_mult_by_fourteen(unsigned char val);

/*
 * MixColumns：对列优先 state 的每列 j（j=0..3），4 个字节按矩阵
 *   [2 3 1 1]
 *   [1 2 3 1]
 *   [1 1 2 3]
 *   [3 1 1 2]
 * 在 GF(2^8) 域上相乘并求和（XOR）。原地操作。
 */
void aes128_mix_columns(unsigned char *state){
    size_t col, row;
    unsigned char tmp[4];
    for(col = 0; col < 4; col++){
        tmp[0] = galois_mult_by_two(state[4*col+0]) ^ galois_mult_by_three(state[4*col+1]) ^ state[4*col+2] ^ state[4*col+3];
        tmp[1] = state[4*col+0] ^ galois_mult_by_two(state[4*col+1]) ^ galois_mult_by_three(state[4*col+2]) ^ state[4*col+3];
        tmp[2] = state[4*col+0] ^ state[4*col+1] ^ galois_mult_by_two(state[4*col+2]) ^ galois_mult_by_three(state[4*col+3]);
        tmp[3] = galois_mult_by_three(state[4*col+0]) ^ state[4*col+1] ^ state[4*col+2] ^ galois_mult_by_two(state[4*col+3]);
        for(row = 0; row < 4; row++){
            state[4*col+row] = tmp[row];
        }
    }
}

/*
 * InvMixColumns：同上，但用逆矩阵（系数 14、11、13、9）：
 *   [14 11 13  9]
 *   [ 9 14 11 13]
 *   [13  9 14 11]
 *   [11 13  9 14]
 * 原地操作。
 */
void aes128_inv_mix_columns(unsigned char *state){
    size_t col, row;
    unsigned char tmp[4];
    for(col = 0; col < 4; col++){
        tmp[0] = galois_mult_by_fourteen(state[4*col+0]) ^
                 galois_mult_by_eleven(state[4*col+1]) ^
                 galois_mult_by_thirteen(state[4*col+2]) ^
                 galois_mult_by_nine(state[4*col+3]);
        tmp[1] = galois_mult_by_nine(state[4*col+0]) ^
                 galois_mult_by_fourteen(state[4*col+1]) ^
                 galois_mult_by_eleven(state[4*col+2]) ^
                 galois_mult_by_thirteen(state[4*col+3]);
        tmp[2] = galois_mult_by_thirteen(state[4*col+0]) ^
                 galois_mult_by_nine(state[4*col+1]) ^
                 galois_mult_by_fourteen(state[4*col+2]) ^
                 galois_mult_by_eleven(state[4*col+3]);
        tmp[3] = galois_mult_by_eleven(state[4*col+0]) ^
                 galois_mult_by_thirteen(state[4*col+1]) ^
                 galois_mult_by_nine(state[4*col+2]) ^
                 galois_mult_by_fourteen(state[4*col+3]);
        for(row = 0; row < 4; row++){
            state[4*col+row] = tmp[row];
        }
    }
}

/* --- GF(2^8) 辅助函数（static，本文件内部使用） --- */

static unsigned char galois_mult_by_two(unsigned char val){
    unsigned char result = val << 1;
    if ((val >> 7) == 1) {
        result = result ^ 0x1b;
    }
    return result;
}

static unsigned char galois_mult_by_three(unsigned char val){
    unsigned char result = galois_mult_by_two(val);
    result = result ^ val;
    return result;
}

static unsigned char galois_mult_by_nine(unsigned char val){
    unsigned char result = galois_mult_by_two(galois_mult_by_two(galois_mult_by_two(val)));
    result = result ^ val;
    return result;
}

static unsigned char galois_mult_by_eleven(unsigned char val){
    unsigned char result = galois_mult_by_two(galois_mult_by_two(galois_mult_by_two(val)));
    result = result ^ galois_mult_by_three(val);
    return result;
}

// 第一次踩坑，GF(2^8)上的加法与减法并不等同，加法是异或，减法则是加法逆元
static unsigned char galois_mult_by_thirteen(unsigned char val){
    unsigned char result = galois_mult_by_two(galois_mult_by_two(galois_mult_by_two(val)));
    result = result ^ galois_mult_by_two(galois_mult_by_two(val));
    result = result ^ val;
    return result;
}

static unsigned char galois_mult_by_fourteen(unsigned char val){
    unsigned char result = galois_mult_by_two(galois_mult_by_two(galois_mult_by_two(val)));
    result = result ^ galois_mult_by_two(galois_mult_by_two(val));
    result = result ^ galois_mult_by_two(val);
    return result;
}
