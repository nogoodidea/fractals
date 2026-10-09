#ifndef MANDELBROT_H
#define MANDELBROT_H


#define MAX_ITERATION 1000
struct frac_s *frac_init(unsigned int wx, unsigned int wy);
void frac_free(struct frac_s *frac);

unsigned short frac_iterate_px(struct frac_s *frac, unsigned int px, unsigned int py);

#endif //MANDELBROT_H
