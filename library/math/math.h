#ifndef CCPP_MATH_H
#define CCPP_MATH_H
#include "../common/common.h"

/* ---------- 最大公約数・最小公倍数 ---------- */

/* 引数は0以上のint。gcd_int(0, 0)は0とする。 */
static inline int gcd_int(int a, int b){
    while (b != 0){
        int remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

/* 引数は0以上のint。結果はlong longで返す。 */
static inline long long lcm_int(int a, int b){
    if (a == 0 || b == 0) return 0;
    return (long long)(a / gcd_int(a, b)) * b;
}



#endif
