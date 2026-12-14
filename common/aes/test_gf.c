/*
 * 临时：验证 aes128_gf.c 里的 6 个 static by-N 函数。
 * 通过 #include 源文件直接访问 static 函数，用通用 GF 乘法器做基准。
 * 编译：gcc -g -Wall -Wextra -pedantic -Icommon/aes common/aes/test_gf.c -o /tmp/opencode/test_gf
 */
#include "aes128_gf.c"
#include <stdio.h>

/* 通用 GF(2^8) 乘法基准：a * b，模 0x11b */
static unsigned char gf_mul(unsigned char a, unsigned char b)
{
    unsigned char p = 0;
    int i;
    for (i = 0; i < 8; i++) {
        if (b & 1)
            p ^= a;
        unsigned char hi = a & 0x80;
        a <<= 1;
        if (hi)
            a ^= 0x1b;
        b >>= 1;
    }
    return p;
}

typedef unsigned char (*mul_fn)(unsigned char);

static int check(const char *name, mul_fn fn, unsigned char n)
{
    int v, fails = 0;
    for (v = 0; v < 256; v++) {
        unsigned char got = fn((unsigned char)v);
        unsigned char want = gf_mul((unsigned char)v, n);
        if (got != want) {
            if (fails < 5)
                printf("  %s(0x%02x): got 0x%02x want 0x%02x\n", name, v, got, want);
            fails++;
        }
    }
    if (fails == 0)
        printf("PASS %s (all 256 values)\n", name);
    else
        printf("FAIL %s (%d mismatches)\n", name, fails);
    return fails;
}

int main(void)
{
    int fails = 0;
    fails += check("galois_mult_by_two",      galois_mult_by_two,      2);
    fails += check("galois_mult_by_three",    galois_mult_by_three,    3);
    fails += check("galois_mult_by_nine",     galois_mult_by_nine,     9);
    fails += check("galois_mult_by_eleven",   galois_mult_by_eleven,   11);
    fails += check("galois_mult_by_thirteen", galois_mult_by_thirteen, 13);
    fails += check("galois_mult_by_fourteen", galois_mult_by_fourteen, 14);
    printf("%d test(s) failed\n", fails);
    return fails;
}
