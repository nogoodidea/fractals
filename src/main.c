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
//#define WINDOW_HEIGHT    (1080 / 2)


struct ctx_s {
    unsigned int    *fb;
    SDL_Window      *win;
    SDL_Renderer    *ren;
    SDL_Texture     *text;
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

void update_state(struct ctx_s *ctx, struct frac_s *frac, long unsigned int ticks){
    for (int i = 0, c = 0; i < WINDOW_HEIGHT; i++){
        for (int j = 0; j < WINDOW_WIDTH; j++, c++){
            //TODO fractial code
            unsigned int color = frac_iterate_px(frac, j, i);
            if(color == MAX_ITERATION){
                // ok wow you saw it.
                ctx->fb[c] = 0xFF000000;
            }else{
                ctx->fb[c] = 0xFFFFFFFF;
            }
        }
    }
}

void render(struct ctx_s *ctx){
    char* pix = NULL;
    int pitch = 0;

    SDL_LockTexture(ctx->text, NULL, (void**)&pix, &pitch);

    for (int i = 0, sp = 0, dp = 0; i < WINDOW_HEIGHT; i++, dp += WINDOW_WIDTH, sp += pitch){
        memcpy(pix + sp, (ctx->fb) + dp, WINDOW_WIDTH * 4);

    }

    SDL_UnlockTexture(ctx->text);  
    SDL_RenderTexture(ctx->ren, ctx->text, NULL, NULL);
    SDL_RenderPresent(ctx->ren);
}

bool loop(struct ctx_s *ctx, struct frac_s *frac){
    if(input()){
        return true;
    }
    update_state(ctx, frac, SDL_GetTicks());
    render(ctx);

    SDL_Delay(1); // delay
    return false;
}



int main(int argc, char** argv){
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        return -1;
    }
    
    struct ctx_s  *ctx  = ctx_init(WINDOW_WIDTH, WINDOW_HEIGHT);
    struct frac_s *frac = frac_init(WINDOW_WIDTH, WINDOW_HEIGHT);

         
    bool done = false;
    do{
      done = loop(ctx, frac);
    } while(done == false);

    frac_free(frac);
    ctx_cleanup(ctx);

    SDL_Quit();

    return 0;
}
