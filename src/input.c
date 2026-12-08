//
// does the keyboard input to control the zoom and fractical
//

#include "mandelbrot.h"

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "input.h"
#include "misc.h"

// KEYBOARD INPUTS

#define ZOOM_AMT        0.0003
#define OFF_AMT_X       0.00001
#define OFF_AMT_Y       0.00001

#define SHIFT_MOD       1000.0
#define CTRL_MOD        0.1

// in nano seconds :)
#define DT_PER_INPUT    100000


// stupid bullshit mapping
#define N_KEY_ZOOM_P      0
#define N_KEY_ZOOM_M      1
#define N_KEY_OFFSET_X_P  2
#define N_KEY_OFFSET_X_M  3
#define N_KEY_OFFSET_Y_P  4
#define N_KEY_OFFSET_Y_M  5
#define N_KEY_QUIT        6
#define N_KEY_RESET       7
// not a key
#define N_KEY_LEN        7

// deal with the keypress array
#define KEY_INDEX(key)  (input->kp[(N_##key)])
    
#define KEY_SWITCH(key,idx,func)                \
        case (key):                               \
        func(input,&(idx),(key),dt);            \
        break;




enum input_state_e{
    RUN,
    MODIFYED,
    RESET,
    QUIT
};

struct keypress_s{
    bool  pressed;
    short key;
    long unsigned int time; // time in millaseconds for starting
    int add; // time that is "tacked on" if we can
};


struct input_s{
    enum input_state_e state;
    long double zoom;
    long double offset_x;
    long double offset_y;

    long unsigned int time; // time of last frame
    // keypress array
    struct keypress_s kp[N_KEY_LEN];
};

// helper

static long double apply_mult(short c, long double v, long double zoom){
    v = v / (2*zoom);
    if(c & KEY_MOD_SHIFT){
        printf("SHIFT");
        v = v * SHIFT_MOD;
    }
    if(c & KEY_MOD_CTRL){
        v = v * CTRL_MOD;
    }
    return v;
}

//
//TODO how to put the dt context in input_s
//

//
// functions to deal with deta time application
//
static long unsigned int get_update_amt(struct keypress_s *keypress, unsigned long int time){
    unsigned long int dt  = time - keypress->time; // deta time - when things happen
    unsigned long int out = (dt+keypress->add)/DT_PER_INPUT;
    keypress->add         = 0; //= (dt+keypress->add) % DT_PER_INPUT; // the hold over for the key
    keypress->time        = 0; // ok need to go cause dealing with 
    return out;
}

static void update_state(struct input_s *input, short c, unsigned long int presses){
    long double v = 0;
    switch(c&0xFF){
        case KEY_ZOOM_P:
            v = input->zoom + apply_mult(c, ZOOM_AMT, 1.0)*presses;
            //if(v > ZOOM_MAX) v = ZOOM_MAX;
            input->zoom = v;
            break;
        case KEY_ZOOM_M:
            v = input->zoom - apply_mult(c, ZOOM_AMT, 1.0)*presses;
            //if(v < ZOOM_MIN) v = ZOOM_MIN;
            input->zoom = v;
            break;
        case KEY_OFFSET_X_P:
            v = input->offset_x + (apply_mult(c, OFF_AMT_X, input->zoom)*presses);
            //if(v > SCALE_X_MAX) v = SCALE_X_MAX;
            input->offset_x = v;
            break;
        case KEY_OFFSET_X_M:
            v = input->offset_x - (apply_mult(c, OFF_AMT_X, input->zoom)*presses);
            //if(v < SCALE_X_MIN) v = SCALE_X_MIN;
            input->offset_x = v;
            break;
        case KEY_OFFSET_Y_P:
            v = input->offset_y + (apply_mult(c, OFF_AMT_Y, input->zoom)*presses);
            //if(v > SCALE_Y_MAX) v = SCALE_Y_MAX;
            input->offset_y = v;
            break;
        case KEY_OFFSET_Y_M:
            v = input->offset_y - (apply_mult(c, OFF_AMT_Y, input->zoom)*presses);
            //if(v < SCALE_Y_MIN) v = SCALE_Y_MIN;
            input->offset_y = v;
            break;
        case KEY_QUIT:
            input->state = QUIT;
            break;
        case KEY_RESET:
            input->state = RESET;
            break;
        default:
            return;
    }
    if(input->state != QUIT && input->state != RESET){
        input->state = MODIFYED;
    }
}

// function to tie the handing of a given key press together
static void handle_keypress(struct input_s *input, struct keypress_s *keypress, long unsigned int dt){
    if(keypress->pressed != true) return; // don't do anything if no
    unsigned long int amt =  get_update_amt(keypress, dt);
    update_state(input, keypress->key, amt);
}

static void handle_keypress_down(struct input_s *input, struct keypress_s *keypress, short key, unsigned long int dt){

    int add = 0;
    if(keypress->pressed == true){ // all setup
        // same or diffrent, if 
        if(keypress->key == key){
            return; // oh ok wow it kinda just is the same. thank you but i allreay know that :)
        }
        // ok so handle the keypress eairy then just update it in place
        handle_keypress(input, keypress, dt);
        add = keypress->add; // add needs to change though
    }
    // set the values we want
    keypress->pressed = true;
    keypress->key = key;
    keypress->time = dt;
    keypress->add = add;
    return;
}

static void handle_keypress_up(struct input_s *input, struct keypress_s *keypress, short key, unsigned long int dt){ // well it's gone jim
    (void) key;

    handle_keypress(input, keypress, dt);
    memset(keypress, '\0', sizeof(struct keypress_s));
    // set it to 0
}

// user functions


void input_resize(struct input_s *input, struct frac_s *frac, short w, short h){
    frac_set_buffer_sz(frac, w, h, input->zoom, input->offset_x, input->offset_y);
    input->state = MODIFYED;
}

bool input_process(struct input_s *input, struct frac_s *frac, unsigned long int time){
    if(input->state == QUIT){
        return true; // exit the program
    }
    if(input->state == RESET){
       input->zoom = 1.0;
       input->offset_x = -0.43;
       input->offset_y = 0.0;
       input->state = MODIFYED;
    }
    
    // calculate the dt offset between when it is and when it isn't
    unsigned long int dt = time - input->time;
    input->time = time; // kinda need that :) 
    // need to process it now
    for(int i = 0; i<N_KEY_LEN;i++){
        // ok need to solve the problem now
        handle_keypress(input, &input->kp[i], dt);
    }
    
    if(input->state == MODIFYED){
        frac_set_params(frac, input->zoom, input->offset_x, input->offset_y); 
    };

    input->state = RUN;
    return false;
}

void input_process_pending_down(struct input_s *input, short c, long unsigned int ms){
    long unsigned int dt = ms - input->time;
    switch(c&0xFF){
        KEY_SWITCH(KEY_ZOOM_P,KEY_INDEX(KEY_ZOOM_P),handle_keypress_down)
        KEY_SWITCH(KEY_ZOOM_M,KEY_INDEX(KEY_ZOOM_M),handle_keypress_down)
        KEY_SWITCH(KEY_OFFSET_X_M,KEY_INDEX(KEY_OFFSET_X_M),handle_keypress_down)
        KEY_SWITCH(KEY_OFFSET_X_P,KEY_INDEX(KEY_OFFSET_X_P),handle_keypress_down)
        KEY_SWITCH(KEY_OFFSET_Y_M,KEY_INDEX(KEY_OFFSET_Y_M),handle_keypress_down)
        KEY_SWITCH(KEY_OFFSET_Y_P,KEY_INDEX(KEY_OFFSET_Y_P),handle_keypress_down)

        KEY_SWITCH(KEY_QUIT,KEY_INDEX(KEY_QUIT),handle_keypress_down)
        KEY_SWITCH(KEY_RESET,KEY_INDEX(KEY_RESET),handle_keypress_down)
   }
}

void input_process_pending_up(struct input_s *input, short c, long unsigned int ms){
    long unsigned int dt = ms - input->time;
    switch(c&0xFF){
        KEY_SWITCH(KEY_ZOOM_P,KEY_INDEX(KEY_ZOOM_P),handle_keypress_up)
        KEY_SWITCH(KEY_ZOOM_M,KEY_INDEX(KEY_ZOOM_M),handle_keypress_up)
        KEY_SWITCH(KEY_OFFSET_X_M,KEY_INDEX(KEY_OFFSET_X_M),handle_keypress_up)
        KEY_SWITCH(KEY_OFFSET_X_P,KEY_INDEX(KEY_OFFSET_X_P),handle_keypress_up)
        KEY_SWITCH(KEY_OFFSET_Y_M,KEY_INDEX(KEY_OFFSET_Y_M),handle_keypress_up)
        KEY_SWITCH(KEY_OFFSET_Y_P,KEY_INDEX(KEY_OFFSET_Y_P),handle_keypress_up)

        KEY_SWITCH(KEY_QUIT,KEY_INDEX(KEY_QUIT),handle_keypress_up)
        KEY_SWITCH(KEY_RESET,KEY_INDEX(KEY_RESET),handle_keypress_up)

   }
}


// this one is for if DT dosn't exist :) (all a bad dream (lieing)
void input_process_pending(struct input_s *input, short c){
    update_state(input,c,1); // little bit of code to make the job faster
}

// starting state
struct input_s *init_input(){
    struct input_s *o = malloc(sizeof(struct input_s));
    if(o == NULL){
        return o;
    }
    o->zoom = 1.0;
    o->offset_x = -0.43;
    o->offset_y = 0.0;
    o->state = MODIFYED;

    memset(o->kp,'\0',sizeof(struct keypress_s)*N_KEY_LEN);

    return o;
}


void input_free(struct input_s *input){
    free(input);
}


