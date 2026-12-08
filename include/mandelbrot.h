#ifndef MANDELBROT_H
#define MANDELBROT_H

#include<stdbool.h>

#define MAX_ITERATION 100
// how many pixels per frac point pretty much
#define FRAC_RATIO    1

struct frac_s *frac_init(unsigned int wx, unsigned int wy);
void frac_free(struct frac_s *frac);

bool frac_update_buffer(struct frac_s *frac);

void frac_set_params(struct frac_s *frac, long double zoom, long double offset_x, long double offset_y);
void frac_set_buffer_sz(struct frac_s *frac, short w, short h, double zoom, double offset_x, double offset_y);

const short *frac_get_buffer(struct frac_s *frac, short *w, short *h);

#endif //MANDELBROT_H
