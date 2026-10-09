
#include <math.h>
#include <stdio.h>
#include <stdbool.h>
#include "complex.h"

complex_t cpx_add(complex_t a, complex_t b){
    complex_t out = {a.r+b.r,a.i+b.i};
    return out;
}

complex_t cpx_sub(complex_t a, complex_t b){
    complex_t out = {a.r-b.r,a.i-b.i};
    return out;
}

complex_t cpx_scale(complex_t c, long double s){
    complex_t out = {c.r*s,c.i*s};
    return out;
}

complex_t cpx_mult(complex_t a, complex_t b){
    complex_t out;
    
    out.r = (a.r*b.r) - (a.i*b.i);
    out.i = (a.r*b.i) + (a.i*b.r);

    return out;
}

complex_t cpx_sq(complex_t a){
    complex_t out; 

    out.r = a.r*a.r - a.i*a.i;
    out.i = (a.r*a.i)*2;
    return out;
}

long double cpx_abs(complex_t c){
    return sqrtl((c.r*c.r) + (c.i*c.i));
}

long double cpx_card(complex_t c){
    return (c.r*c.r) + (c.i*c.i);
}

complex_t cpx_init(long double r, long double i){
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
    printf("(%LF,%LF)", c.r, c.i);
}
