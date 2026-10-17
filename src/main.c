#include <stdlib.h>
#include <stdio.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

// local inc
#include "complex.h"
#include "mandelbrot.h"

// defines

#define WINDOW_WIDTH     (1920 / 2)
#define WINDOW_HEIGHT    (1920 / 2)

// how many pixels per frac point pretty much
#define FRAC_RATIO       1

struct ctx_s {
    unsigned int    *fb;
    // COLOR BUFFER goes here
    SDL_Window      *win;
    SDL_Renderer    *ren;
    SDL_Texture     *text;
    unsigned int    x_sz;
    unsigned int    y_sz;
};

struct ctx_s *ctx_init(){
    struct ctx_s *out = malloc(sizeof(struct ctx_s));
    out->fb   = malloc(sizeof(int)*WINDOW_WIDTH*WINDOW_HEIGHT);

    out->win  = SDL_CreateWindow("SDL3 window", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    out->ren  = SDL_CreateRenderer(out->win, NULL);
    out->text = SDL_CreateTexture(out->ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH, WINDOW_HEIGHT);

    if(out->fb == NULL || out->win == NULL || out->ren == NULL || out->text == NULL){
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
    free(ctx->fb);
    ctx->text = NULL;
    ctx->ren  = NULL;
    ctx->win  = NULL;
    ctx->fb   = NULL;
    free(ctx);
}


bool input(){
    SDL_Event e;
    while (SDL_PollEvent(&e)){
        if(e.type == SDL_EVENT_QUIT) return true;
        if(e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_ESCAPE) return true;
    }
    return false;
}

bool update_state(struct ctx_s *ctx, struct frac_s *frac, long unsigned int ticks){
    // update the state or don't
    if(frac_update_buffer(frac) == false){ return false; }

    (void)ticks;// want to do something tripy with this maybe very the color pallet slightly
    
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
            ipix[x] = ((buf[f+(x/FRAC_RATIO)] == MAX_ITERATION) ? 0xFFFFFFFF: 0xFF000000); 
        }
        c+=pitch;
        if((y % FRAC_RATIO) == (FRAC_RATIO-1)) f+=w;
    }
    printf("render done\n");

    SDL_UnlockTexture(ctx->text);
    return true; // need to rerender
}

void render(struct ctx_s *ctx){
  
    SDL_RenderTexture(ctx->ren, ctx->text, NULL, NULL);
    SDL_RenderPresent(ctx->ren);
}

bool loop(struct ctx_s *ctx, struct frac_s *frac){
    if(input()){
        return true;
    }
    if(update_state(ctx, frac, SDL_GetTicks())){
        render(ctx);
    }

    SDL_Delay(1); // delay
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

         
    bool done = false;
    do{
      done = loop(ctx, frac);
    } while(done == false);

    frac_free(frac);
    ctx_cleanup(ctx);

    SDL_Quit();

    return 0;
}
