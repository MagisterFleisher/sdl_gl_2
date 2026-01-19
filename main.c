#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <assert.h>
#include <stdbool.h>
#include "SDL.h"
#include "SDL_opengl.h"


#define WINDOW_INIT_WIDTH 720
#define WINDOW_INIT_HEIGHT 380

typedef int error_t;

struct WindowBasics {
    struct {
        int height;
        int width;
    } window_dimensions;
    
    struct {  /* These are floats in OpenGL*/
        float red;
        float green;
        float blue;
        float alpha;
    } background_color;
    
    char *window_title;

    SDL_Window *window;
    SDL_GLContext context;
};


void
randomBackgroundColor(struct WindowBasics *basics) {
    assert(NULL != basics);
    basics->background_color.red = (rand() % 256) / 256.0;
    basics->background_color.green =  (rand() % 256) / 256.0;
    basics->background_color.blue = (rand() % 256) / 256.0;
}

error_t
initSdlOpenGL(struct WindowBasics *basics) {
    error_t error = 0;
    uint32_t WindowFlags = SDL_WINDOW_OPENGL;
    
    basics->window_dimensions.height = WINDOW_INIT_HEIGHT;
    basics->window_dimensions.width = WINDOW_INIT_WIDTH;
    basics->window_title = "OpenGL Test";
    basics->background_color.alpha = 1.f;
    basics->background_color.red = 0.0f;
    basics->background_color.green = 0.0f;
    basics->background_color.blue = 0.0f;

    basics->window = SDL_CreateWindow(
        basics->window_title, 0, 0, 
        basics->window_dimensions.width, basics->window_dimensions.height, 
        WindowFlags);
    if(NULL == basics->window) {
        error += 1;
    }
    
    basics->context = SDL_GL_CreateContext(basics->window);
    if(NULL == basics->context) {
        error += 1;
    }

    return error;
}

error_t
destroySdlOpenGL(struct WindowBasics *basics) {
    error_t error = 0;
    
    SDL_GL_DeleteContext(basics->context);
    SDL_DestroyWindow(basics->window);

    return error;
}

error_t 
programLoop(void) {
    error_t error = 0;
    struct WindowBasics basics;
    error += initSdlOpenGL(&basics);
    assert(basics.window);
    assert(basics.context);
    bool continue_event_loop = true;
    bool full_screen = false;

    while (continue_event_loop) {
        SDL_Event Event;
        while (SDL_PollEvent(&Event)) {
            if (Event.type == SDL_KEYDOWN) {
                switch (Event.key.keysym.sym) {
                    case SDLK_ESCAPE: {
                        (void) fprintf(stderr, "ESCAPE\n");
                        continue_event_loop = false;
                        break; }
                    case SDLK_f: {
                        (void) fprintf(stderr, "F\n");
                        full_screen = !full_screen;
                        if(true == full_screen) {
                            SDL_DisplayMode full_screen_size;
                            if(0 > SDL_GetCurrentDisplayMode(0, &full_screen_size)) {
                                (void) fprintf(stderr, "Error getting fullscreen size");
                            }
                            basics.window_dimensions.height = full_screen_size.h;
                            basics.window_dimensions.width = full_screen_size.w;
                            if(0 > SDL_SetWindowFullscreen(basics.window, SDL_WINDOW_FULLSCREEN_DESKTOP)) {
                                (void) fprintf(stderr, "Error setting fullscreen");
                            }
                        } else {
                            basics.window_dimensions.height = WINDOW_INIT_HEIGHT;
                            basics.window_dimensions.width = WINDOW_INIT_WIDTH;
                            if(0 > SDL_SetWindowFullscreen(basics.window,  0)) {
                                (void) fprintf(stderr, "Error witth full screen changing.");
                            }
                        }
                        break;
                    }
                    case SDLK_SPACE : {
                        (void) fprintf(stderr, "SPACE\n");
                        basics.background_color.red = 0;
                        basics.background_color.green = 0;
                        basics.background_color.blue = 0;
                        randomBackgroundColor(&basics);
                        (void) fprintf(stderr, "RED: %f\tGREEN: %f\tBLUE: %f\n", basics.background_color.red, basics.background_color.green, basics.background_color.blue);
                        break;
                    }
                    case SDLK_q : {
                        (void) fprintf(stderr, "Q\n");
                        continue_event_loop = false;
                    }
                    default: {
                        break;
                    }
                }
            } else if (Event.type == SDL_QUIT) {
                (void) fprintf(stderr, "Exiting...");
                continue_event_loop = 0;
            }
        }
        //(void) fprintf(stderr, "width: %d\nheight: %d", basics.window_dimensions.width, basics.window_dimensions.height);        
        glViewport(0, 0, basics.window_dimensions.width, basics.window_dimensions.height);
        
        glClearColor(basics.background_color.red, basics.background_color.green, basics.background_color.blue, 0.f);
        
        glClear(GL_COLOR_BUFFER_BIT);

        SDL_GL_SwapWindow(basics.window);
    }

    error += destroySdlOpenGL(&basics);
    return error;
}

int main (void) {
    error_t error = 0;
    srand(time(NULL));
    error = programLoop();
    return error;
}