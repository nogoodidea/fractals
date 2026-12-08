#ifndef INPUT_H
#define INPUT_H

// TODO what other functions do we want to support for ui?

#include <stdbool.h>

// defines

#define KEY_ZOOM_P      '='
#define KEY_ZOOM_M      '-'

#define KEY_OFFSET_X_P  'l'
#define KEY_OFFSET_X_M  'h'

#define KEY_OFFSET_Y_P  'j'
#define KEY_OFFSET_Y_M  'k'

#define KEY_QUIT        'q'
#define KEY_RESET       ' '

//
#define KEY_MOD_SHIFT   (1<<8)
#define KEY_MOD_CTRL    (1<<7)

// functions

struct input_s *init_input();
void input_free(struct input_s *input);

bool input_process(struct input_s *input, struct frac_s *frac, long unsigned int dt);
void input_process_pending_down(struct input_s *input, short c, long unsigned int ms);
void input_process_pending_up(struct input_s *input, short c, long unsigned int ms);

void input_resize(struct input_s *input, struct frac_s *frac, short w, short h);


#endif // INPUT_H
