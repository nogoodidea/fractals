#ifndef MANDELBROT_H
#define MANDELBROT_H

#include<stdbool.h>

#define MAX_ITERATION 1000

struct frac_s *frac_init(unsigned int wx, unsigned int wy);
void frac_free(struct frac_s *frac);

bool frac_update_buffer(struct frac_s *frac);
const short *frac_get_buffer(struct frac_s *frac, short *w, short *h);

#endif //MANDELBROT_H
