#ifndef COMPLEX_H
#define COMPLEX_H

#include<stdbool.h>


#define FP_DTYPE double
typedef FP_DTYPE fp_t;

typedef struct {
    fp_t r;
    fp_t i;
} complex_t;

complex_t cpx_add(complex_t a, complex_t b);
complex_t cpx_sub(complex_t a, complex_t b);

complex_t cpx_mult(complex_t a, complex_t b);

complex_t cpx_sq(complex_t a);

fp_t cpx_abs(complex_t c);
fp_t cpx_card(complex_t c);


complex_t cpx_init(fp_t r, fp_t i);

void cpx_print(complex_t r);

bool cpx_eq(complex_t c1, complex_t c2);

#endif // COMPLEX_H
