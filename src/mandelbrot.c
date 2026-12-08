// stuff
#include "mandelbrot.h"
#include "complex.h"
#include "misc.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>


#define PERIOD          20

// limits and the like
#define SCALE_X_MIN  -2.00
#define SCALE_X_MAX   0.47
#define SCALE_Y_MIN  -1.12
#define SCALE_Y_MAX   1.12

#define ZOOM_MIN      0.50
#define ZOOM_MAX      1000000.0


// defines for data structures
//
//

enum frac_state_e{
    RESET,
    RESIZE,
    REDRAW,
    DONE,
};

struct frac_s{
    enum frac_state_e state;    // rendering state
    short *buffer;              // int16 of the size
    short buf_width;            //
    short buf_hight;            //
    long double scale_x;        //
    long double scale_y;        //
    
    long double offset_x;   // the zoom offset for x
    long double offset_y;   // the zoom offset for y
};

struct point_s{
    short x;
    short y;
};

enum dir_e{
    UP = 0,
    RIGHT,
    DOWN,
    LEFT,
    DIR_MAX,
};

// macros

#define IDX_BUF(x,y) (frac->buffer[frac->buf_width*(y)+(x)])
#define IDX_BUF_PT(p) (frac->buffer[frac->buf_width*((p).y) + ((p).x)])

void frac_compute_scale(struct frac_s *frac, long double zoom, long double offset_x, long double offset_y){

    frac->scale_x = ((SCALE_X_MAX-SCALE_X_MIN)/zoom)/frac->buf_width;
    frac->scale_y = ((SCALE_Y_MAX-SCALE_Y_MIN)/zoom)/frac->buf_hight;
    

    frac->offset_x = ((frac->scale_x)+(offset_x));
    frac->offset_y = (frac->scale_y+(offset_y));
}

void frac_reset_buffer(struct frac_s *frac){
    memset(frac->buffer,0xFFFFFFFF, sizeof(short) * frac->buf_width*frac->buf_hight);
}

// to allow for 
const short *frac_get_buffer(struct frac_s *frac, short *w, short *h){
    if(w){*w = frac->buf_width;}
    if(h){*h = frac->buf_hight;}
    return frac->buffer;
}

void frac_set_params(struct frac_s *frac, long double zoom, long double offset_x, long double offset_y){
   frac_compute_scale(frac, zoom, offset_x, offset_y);
    if(frac->state != RESIZE){
        frac->state = REDRAW;
    };
}

void frac_set_buffer_sz(struct frac_s *frac, short w, short h, double zoom, double offset_x, double offset_y){
    frac->state = RESIZE;
    frac->buf_width = w;
    frac->buf_hight = h;
    frac_compute_scale(frac, zoom, offset_x, offset_y); // kinda needs to just run this again
}


// init
struct frac_s *frac_init(unsigned int wx, unsigned int wy){
    struct frac_s *frac = malloc(sizeof(struct frac_s));
    if(frac == NULL){
        return NULL;
    }
    frac->state = DONE;
    frac->buf_width = wx;
    frac->buf_hight = wy;

    frac->buffer = malloc(sizeof(short)*wx*wy);
    if(frac->buffer == NULL){
        free(frac);
        return NULL;
    }
    frac_reset_buffer(frac);

    return frac;
}

void frac_free(struct frac_s *frac){
    free(frac->buffer);
    free(frac);
}

complex_t frac_translate_px(struct frac_s *frac, struct point_s p){
    return cpx_init(
            ((p.x-frac->buf_width/2) * frac->scale_x) + frac->offset_x,
            ((p.y-frac->buf_hight/2) * frac->scale_y) + frac->offset_y
        );
}

// function to check if in the cardiod or bulb of the fractcal
bool frac_check_bulb(complex_t c){
    long double p = sqrt(pow(c.r-(1/4),2)+pow(c.i,2));
    if( c.r <= p - 2*pow(p,2) + (1/4)) return true;// in cardioid
    if( pow(( c.r + 1),2) + pow(c.i,2) <= (1/16)) return true;

    return false;
}

// plotting a indvidual pixel with time depth algorithem
short frac_iterate_px(struct frac_s *frac, struct point_s pt){
    

    unsigned short iterations = 0;
    int period              = 0;
    complex_t old_z         = cpx_init(0,0);

    complex_t z = cpx_init(0,0);
    complex_t c = frac_translate_px(frac, pt);

    /*if(frac_check_bulb(c)){
        return MAX_ITERATION;
    }*/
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

    return iterations;
}

short frac_calculate_or_return(struct frac_s *frac, struct point_s p){
    if( IDX_BUF_PT(p) != -1){
        return IDX_BUF_PT(p);
    }
    return (IDX_BUF_PT(p) = frac_iterate_px(frac, p));
}

// 
// points and directions
//

// rotate right
enum dir_e dir_rot(enum dir_e dir){
    return (dir + 1) % DIR_MAX;
}

//rotate left
enum dir_e dir_rot_b(enum dir_e dir){
    return (dir - 1) % DIR_MAX;
}

enum dir_e dir_rot_f(enum dir_e dir){
    return (dir - 2) % DIR_MAX;
}

void dir_print(enum dir_e dir){
    switch(dir){
        case UP:
            printf("UP");
            break;
        case LEFT:
            printf("LEFT");
            break;
        case DOWN:
            printf("DOWN");
            break;
        case RIGHT:
            printf("RIGHT");
            break;
        case DIR_MAX:
            printf("ERROR VALUE");
            break;
    }
}

struct point_s move_next_point(struct point_s p, enum dir_e d){
    struct point_s o = p; 
    switch(d){
        case UP:
            o.y -= 1;
            return o;
        case DOWN:
            o.y += 1;
            return o;
        case LEFT:
            o.x -= 1;
            return o;
        case RIGHT:
            o.x += 1;
            return o;
        case DIR_MAX:
            PANIC("invalid dir to move");
    }
    PANIC("invalid dir to move");
}

void point_print(struct point_s p){
    printf("(%u, %u)", p.x, p.y);
}

bool point_bound_check(struct frac_s *frac, struct point_s p){
    if( p.x < 0 || p.y < 0 ){
        return false;
    }
    if( frac->buf_width <= p.x || frac->buf_hight <= p.y ){
        return false;
    }
    return true;
}



// functions for doing edge traceing for the fractial
//TODO
void frac_flood_fill(struct frac_s *frac, struct point_s point, short depth){
    // know how we are filling
    (void) frac;
    (void) depth;

    //easy and dumb method for rn
    //check yourself
    if(!point_bound_check(frac, point) || IDX_BUF_PT(point) != -1){
        return;
    }

    IDX_BUF_PT(point) = depth;
    // simple for rn
    enum dir_e d = UP;
    for(int i = 0; i<4;i+=1,d=dir_rot(d)){
        frac_flood_fill(frac, move_next_point(point,d),depth);
    }
    return;
}

//TODO EDGE check
//
// ok so roughly we are here
// X
//
// first check the adg pointers
void frac_edge_trace(struct frac_s *frac, struct point_s start_point, short depth){
    // ok so we found the thing we want and know the depth
    // can we go around it fully.
    // ok check the adg pixels.
    // choose a dir (i like right) cause we should know up and left.
    enum dir_e dir = LEFT;
    struct point_s point = start_point;

    // quick and dirty little thing
    struct point_s midpoint = start_point;
    
    int pc = 0; // point count

    do{
        // check the point 
        
        short d = -1;
        int i = 0;
        struct point_s np = {0,0};  
        for(; i<4; i++, dir = dir_rot_b(dir) ){
            np = move_next_point(point,dir);

            if(point_bound_check(frac, np)){
                d = frac_calculate_or_return(frac,np);
            }else{
                d = -1; // hit the edge!!
            }
            if(d == depth){
                break;
            }
        } // check 4 adg points. if they all are wrong break
        if(i == 4){
            // a disconected bulb
            // worth a shot but just exit eairly
            return;
            //PANIC("FAILSAFE");
        }

        point = np;

        // update the midpoint
        dir = dir_rot(dir); // rotate up so thet next one follows 
        midpoint.y += point.y;
        midpoint.x += point.x;
        pc += 1;

    } while(point.x != start_point.x || point.y != start_point.y);

    // we got here now
    // avg for the midpoint (mostlikely to hit something)
    midpoint.y = midpoint.y/pc;
    midpoint.x = midpoint.x/pc;


    frac_flood_fill(frac, start_point, depth);
    
    return;    
}



bool frac_update_buffer(struct frac_s *frac){
    if( frac->state == DONE){
        return false; //nothing to do
    }
    else if( frac->state == RESIZE ){
        // somethings changed regenerate
        frac->buffer = realloc(frac->buffer, sizeof(short)*frac->buf_width*frac->buf_hight);
        frac_reset_buffer(frac);
    }
    else if(frac->state == REDRAW ){
        frac_reset_buffer(frac);
    }

    // ok now to do this thing
    // need to populate the buffer
    // RN no edge following can do easyer optimisations
    for(int y = 0, c = 0; y < frac->buf_hight; y+=1){
        for(int x = 0; x < frac->buf_width; x+=1, c+=1){
            struct point_s px = {x,y};
            if( frac->buffer[c] == -1){
                if( (frac->buffer[c] = frac_iterate_px(frac, px)) == MAX_ITERATION){
                    frac_edge_trace(frac, px, frac->buffer[c]);
                }
            }
        }
    }

    frac->state = DONE;
    printf("frac done\n");
    return true; // render it again
}

