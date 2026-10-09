#ifndef COMPLEX_H
#define COMPLEX_H

#include<stdbool.h>

typedef struct {
    long double r;
    long double i;
} complex_t;

complex_t cpx_add(complex_t a, complex_t b);
complex_t cpx_sub(complex_t a, complex_t b);

complex_t cpx_mult(complex_t a, complex_t b);

complex_t cpx_sq(complex_t a);

long double cpx_abs(complex_t c);
long double cpx_card(complex_t c);


complex_t cpx_init(long double r, long double i);

void cpx_print(complex_t r);

bool cpx_eq(complex_t c1, complex_t c2);

#endif // COMPLEX_H
