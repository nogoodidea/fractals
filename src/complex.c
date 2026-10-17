#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "complex.h"

// needs enough
/*
#define SCALE_FACTOR (8-(sizeof(FP_DTYPE)*8))

#define SCALE_SHIFT  ( (FP_DTYPE) 1 << SCALE_FACTOR)

#define ADD(a,b)    ( (a) + (b) )
#define SUB(a,b)    ( (a) - (b) )
#define MULT(a,b)   ( (FP_DTYPE) ( ( ( (long long int)(a) / SCALE_SHIFT) * ( (long long int)(b) / SCALE_SHIFT) ) >>  (SCALE_FACTOR/2)))
#define MULT_S(a,b) ( (FP_DTYPE) ( ( (long long int)(a) / SCALE_SHIFT) * ( (long long int)(b) / 1) ))

#define DIV(a,b)    ( ( (a) / (b) ) * (SCALE_SHIFT / SCALE_SHIFT) )
*/

#define ADD(a,b)    ( (a) + (b) )
#define SUB(a,b)    ( (a) - (b) )
#define MULT(a,b)   ( (a) * (b) )
#define MULT_S(a,s) ( (a) * (s))

#define DIV(a,b)    (a) / (b)


inline fp_t fp_add(fp_t a, fp_t b){
    return ADD(a,b);
}

inline fp_t fp_sub(fp_t a, fp_t b){
    return SUB(a,b);
}

inline fp_t fp_mult(fp_t a, fp_t b){
    return MULT(a,b);
}

inline fp_t fp_div(fp_t a, fp_t b){
    return DIV(a,b);
}

fp_t fp_initfl(long double f){
    // TEST
    return f;
}

void fp_print(fp_t a){
    printf("%f",a);
}

complex_t cpx_add(complex_t a, complex_t b){
    complex_t out = {ADD(a.r,b.r), ADD(a.i,b.i)};
    return out;
}

complex_t cpx_sub(complex_t a, complex_t b){
    complex_t out = {SUB(a.r,b.r), SUB(a.i,b.i)};
    return out;
}

complex_t cpx_scale(complex_t c, long double s){
    complex_t out = {MULT_S(c.r,s), MULT_S(c.i,s)};
    return out;
}

complex_t cpx_mult(complex_t a, complex_t b){
    complex_t out;
    
    out.r = SUB(MULT(a.r,b.r),MULT(a.i,b.i));
    out.i = ADD(MULT(a.r,b.i), MULT(a.i,b.r));

    return out;
}

complex_t cpx_sq(complex_t a){
    complex_t out; 

    out.r = SUB(MULT(a.r,a.r), MULT(a.i,a.i));
    out.i = MULT_S(MULT(a.r, a.i),2);
    return out;
}

fp_t cpx_card(complex_t c){
    fp_t fp = SUB(MULT(c.r, c.r),MULT(c.i,c.i));
    return fp;
}

complex_t cpx_init(fp_t r, fp_t i){
    complex_t out = {
        r,
        i
    };

    return out;
}

bool cpx_eq(complex_t c1, complex_t c2){
    return (c1.r == c2.r) && (c1.i == c2.i);
}

void cpx_print(complex_t c){
    fp_print(c.r);
    puts(" + ");
    fp_print(c.i);
    puts("i");
}
