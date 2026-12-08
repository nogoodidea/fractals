#include "mandelbrot.h"

#include <math.h>
#include <stdio.h>

#define PI 3.1415926

//
// implements the coloring 
//

double srgb_gamma(double Rp){
    if(Rp <= 0.04045){
        return Rp/12.92;
    }
    return pow(((Rp+0.055)/1.055),2.4);
}

double srgb_inv_gamma(double R){
    if(R <= 0.0031308){
        return R * 12.92;
    }
    return (1.055) * pow(R,1.0/2.4) - 0.055;
}

double map_iters(short iters, short colors){
    return fmod(powl(powl(iters/((double)MAX_ITERATION),0.5)*colors,1.5),colors);
}

//https://en.wikipedia.org/wiki/Plotting_algorithms_for_the_Mandelbrot_set
unsigned int map_iters_rgb(short iters){
   double c = map_iters(iters,255.0)/255.0;
   int r = 0xFF & (int)round(c*20);
   int g = 0xFF & (int)round(50.0 + c*200);
   int b = 0xFF & (int)round(50.0+c*6);
   return 0xFF000000 | (int) b << 16 | (int) g << 8 | (int) r;
}

unsigned int map_iters_gradiant(short iters){
    double c = ( ((double)iters)/MAX_ITERATION)*255.0;
    int    g = 0xFF & ((int) (c));
    return 0xFF000000 | (int) g << 16 | (int) g << 8 | (int) g;
}


