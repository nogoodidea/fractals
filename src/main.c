#include <stdlib.h>
#include <stdio.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

// local inc
#include "complex.h"
#include "mandelbrot.h"
#include "color.h"
#include "input.h"

// defines

#define WINDOW_WIDTH     (1920 / 2)
#define WINDOW_HEIGHT    (1920 / 2)


struct ctx_s {
    // COLOR BUFFER goes here
    SDL_Window      *win;
    SDL_Renderer    *ren;
    SDL_Texture     *text;
    unsigned int    x_sz;
    unsigned int    y_sz;
};

struct ctx_s *ctx_init(){
    struct ctx_s *out = malloc(sizeof(struct ctx_s));
    out->win  = SDL_CreateWindow("SDL3 window", WINDOW_WIDTH, WINDOW_HEIGHT,0);
    out->ren  = SDL_CreateRenderer(out->win, NULL);
    out->text = SDL_CreateTexture(out->ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH, WINDOW_HEIGHT);

    if(out->win == NULL || out->ren == NULL || out->text == NULL){
        SDL_OutOfMemory();
        exit(1);
    }
    
    // ok going to go through
    out->x_sz = WINDOW_WIDTH;
    out->y_sz = WINDOW_HEIGHT;
    
    return out;
}

void ctx_cleanup(struct ctx_s *ctx){
    SDL_DestroyTexture(ctx->text);
    SDL_DestroyRenderer(ctx->ren);
    SDL_DestroyWindow(ctx->win);
    ctx->text = NULL;
    ctx->ren  = NULL;
    ctx->win  = NULL;
    free(ctx);
}

#define scancode_match(u,c) case SDLK_##u:  \
    out = c;                                      \
    break;

short map_sdl_key(SDL_Event e){
    short out = 0;

    // maps
    switch(e.key.key){
        scancode_match(A,'a');
        scancode_match(B,'b');
        scancode_match(C,'c');
        scancode_match(D,'d');
        scancode_match(E,'e');
        scancode_match(F,'f');
        scancode_match(G,'g');
        scancode_match(H,'h');
        scancode_match(I,'i');
        scancode_match(J,'j');
        scancode_match(K,'k');
        scancode_match(L,'l');
        scancode_match(M,'m');
        scancode_match(N,'n');
        scancode_match(O,'o');
        scancode_match(P,'p');
        scancode_match(Q,'q');
        scancode_match(R,'r');
        scancode_match(S,'s');
        scancode_match(T,'t');
        scancode_match(U,'u');
        scancode_match(V,'v');
        scancode_match(W,'w');
        scancode_match(X,'x');
        scancode_match(Y,'y');
        scancode_match(Z,'z');
        
        scancode_match(MINUS,'-');
        scancode_match(EQUALS,'=');
        scancode_match(SPACE,' ');
        scancode_match(TAB,'\t');
        default:
            return 0;
    }

    if(out == 0){
        return 0;
    }
    if(e.key.mod & SDL_KMOD_SHIFT){
        printf("SHIFT");
        out |= KEY_MOD_SHIFT;
    }
    if(e.key.mod & SDL_KMOD_CTRL){
        out |= KEY_MOD_CTRL;
    }
    return out;
}


bool sinput(struct frac_s *frac, struct input_s *input){
    SDL_Event e;
    while (SDL_PollEvent(&e)){
        if(e.type == SDL_EVENT_QUIT) return true;
        if(e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_ESCAPE) return true;
        if(e.type == SDL_EVENT_WINDOW_RESIZED){
            input_resize(input, frac, (e.window.data1/FRAC_RATIO), (e.window.data2/FRAC_RATIO));
        }

        if(e.type == SDL_EVENT_KEY_UP){
            short c = map_sdl_key(e);
            if(c == 0) continue;
            input_process_pending_up(input, c, e.key.timestamp);
        }
        if(e.type == SDL_EVENT_KEY_DOWN){
            short c = map_sdl_key(e);
            if(c == 0) continue;
            input_process_pending_down(input, c, e.key.timestamp);
        }
    }
    return input_process(input, frac, SDL_GetTicksNS());
}

bool update_state(struct ctx_s *ctx, struct frac_s *frac){
    // update the state or don't
    if(frac_update_buffer(frac) == false){ return false; }

    short w = 0;
    short h = 0;
    const short *buf = frac_get_buffer(frac,&w,&h);
    // ok we need to update this

    // code for rendering to pixels
    char* pix = NULL;
    int pitch = 0;

    SDL_LockTexture(ctx->text, NULL, (void**)&pix, &pitch);
    for(unsigned int y = 0, c = 0, f = 0; y < ctx->y_sz; y+=1){
        int* ipix = (int*) (pix+c);
        for(unsigned int x = 0; x < ctx->x_sz; x+=1){
            //ipix[x] = ((buf[f+(x/FRAC_RATIO)] == MAX_ITERATION) ? 0xFFFFFFFF: 0xFF000000); 
            //ipix[x] = (buf[f+(x/FRAC_RATIO)] == MAX_ITERATION)? 0xFF000000: (map_iters_gradiant(buf[f+(x/FRAC_RATIO)])); 
            ipix[x] = map_iters_gradiant(buf[f+(x/FRAC_RATIO)]); 

        }
        c+=pitch;
        if((y % FRAC_RATIO) == (FRAC_RATIO-1)) f+=w;
    }

    SDL_UnlockTexture(ctx->text);
    return true; // need to rerender
}

void render(struct ctx_s *ctx){
    SDL_RenderTexture(ctx->ren, ctx->text, NULL, NULL);
    SDL_RenderPresent(ctx->ren);
}

bool loop(struct ctx_s *ctx, struct frac_s *frac, struct input_s *input){
    long int t = SDL_GetTicks();
    if(sinput(frac, input)){
        return true;
    }

    if(update_state(ctx, frac)){
        render(ctx);
    }

    t = ((t - SDL_GetTicks())-1000); // try to do rendering in time
    if(t > 0){
        SDL_Delay(t);
    }


    return false;
}



int main(int argc, char** argv){
    (void) argc;
    (void) argv;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        return -1;
    }

    struct ctx_s  *ctx  = ctx_init(WINDOW_WIDTH, WINDOW_HEIGHT);
    struct frac_s *frac = frac_init(WINDOW_WIDTH/FRAC_RATIO, WINDOW_HEIGHT/FRAC_RATIO);
    struct input_s *input = init_input();

         
    bool done = false;
    do{
      done = loop(ctx, frac, input);
    } while(done == false);

    input_free(input);
    frac_free(frac);
    ctx_cleanup(ctx);

    SDL_Quit();

    return 0;
}
