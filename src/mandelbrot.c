// stuff
#include "mandelbrot.h"
#include "complex.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define SCALE_X_MIN  -2.00
#define SCALE_X_MAX   0.47
#define SCALE_Y_MIN  -1.12
#define SCALE_Y_MAX   1.12

#define PERIOD          20

// defines for data structures
//
//

enum frac_state_e{
    RESET,      // 
    NORMAL,     // normal operation 
    EDGE_TRACE, // 
    FLOOD_FILL, //
    DONE,
};

struct frac_s{
    enum frac_state_e e;    // rendering state
    short *buffer;          // int16 of the size
    short buf_width;        //
    short buf_hight;        //
    long double scale_x;    //
    long double scale_y;    //
    long double zoom;       // the fractal zoom.
    
    long double offset_x;   // the zoom offset for x
    long double offset_y;   // the zoom offset for y

    //edge checking algorithem
    struct edge_s *edge_ck;
};

// controls data for mirroring
struct edge_s{
    
};

// macros

#define IDX_BUF(x,y) (frac->buffer[frac->buf_width*(y)+(x)])

void frac_compute_scale(struct frac_s *frac){
    frac->scale_x = ((SCALE_X_MAX-SCALE_X_MIN)*frac->zoom)/frac->buf_width;
    frac->scale_y = ((SCALE_Y_MAX-SCALE_Y_MIN)*frac->zoom)/frac->buf_hight;
    printf("x: %LF, y: %LF\n", frac->scale_x, frac->scale_y);
    
    frac->offset_x = SCALE_X_MIN*frac->zoom;
    frac->offset_y = SCALE_Y_MIN*frac->zoom;
    printf("x: %LF, y: %LF\n", frac->offset_x, frac->offset_y);
}

void frac_reset_buffer(struct frac_s *frac){
    memset(frac->buffer,0xFFFFFFFF, sizeof(short) * frac->buf_width*frac->buf_hight);
}


// init
struct frac_s *frac_init(unsigned int wx, unsigned int wy){
    struct frac_s *frac = malloc(sizeof(struct frac_s));
    if(frac == NULL){
        return NULL;
    }
    frac->e = NORMAL;
    frac->buf_width = wx;
    frac->buf_hight = wy;

    frac->buffer = malloc(sizeof(short)*wx*wy);
    if(frac->buffer == NULL){
        free(frac);
        return NULL;
    }
    frac_reset_buffer(frac);


    frac->zoom = 1.0;
    frac_compute_scale(frac);
    return frac;
}

void frac_free(struct frac_s *frac){
    free(frac->buffer);
    free(frac);
}

complex_t frac_translate_px(struct frac_s *frac, unsigned int px, unsigned int py){
    return cpx_init(px*frac->scale_x + frac->offset_x, px*frac->scale_y + frac->offset_y);
}

// scaleing functions

// plotting a indvidual pixel with time depth algorithem
unsigned short frac_iterate_px(struct frac_s *frac, unsigned int px, unsigned int py){

    unsigned short iterations = 0;
    int period              = 0;
    complex_t old_z         = cpx_init(0,0);

    complex_t z = cpx_init(0,0);
    complex_t c = frac_translate_px(frac, px, py);

    //TESTING
    
    while( cpx_card(z) <= 4.0 && iterations < MAX_ITERATION){
        z = cpx_add(cpx_sq(z),c);
        iterations++;
        period++;
        if(cpx_eq(z,old_z)){
            iterations = MAX_ITERATION;
            break;
        }

        if(period > PERIOD){
            old_z = z;
            period = 0;
        }

    };

    if(iterations == MAX_ITERATION){
        cpx_print(c);
        printf("px: %u, py: %u",px,py);
    }

    return iterations;
}


