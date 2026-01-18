#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include "SDL.h"
#include "SDL_opengl.h"

#define WinWidth 1000
#define WinHeight 1000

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


error_t 
programLoop(void) {
    error_t error = 0;
    uint32_t WindowFlags = SDL_WINDOW_OPENGL;
    
    struct WindowBasics basics;
    
    basics.window_dimensions.height = 380;
    basics.window_dimensions.width = 720;
    basics.window_title = "OpenGL Test";
    
    basics.window = SDL_CreateWindow(basics.window_title, 0, 0, basics.window_dimensions.width, basics.window_dimensions.height, WindowFlags);
    assert(basics.window);
    
    basics.context = SDL_GL_CreateContext(basics.window);
    assert(basics.context);

    uint32_t Running = 1;
    uint32_t FullScreen = 0;

    while (Running) {
        SDL_Event Event;
        while (SDL_PollEvent(&Event)) {
            if (Event.type == SDL_KEYDOWN) {
                switch (Event.key.keysym.sym) {
                    case SDLK_ESCAPE: {
                        Running = 0;
                        break; }
                    case 'f': {
                        FullScreen = !FullScreen;
                        if (FullScreen) {
                            SDL_SetWindowFullscreen(basics.window, WindowFlags | SDL_WINDOW_FULLSCREEN_DESKTOP);
                        } else {
                            SDL_SetWindowFullscreen(basics.window, WindowFlags);
                        }
                        break; 
                    }
                    default: {
                        break;
                    }
                }
            } else if (Event.type == SDL_QUIT) {
                Running = 0;
            }
        }
        glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);

    float x, y, i;

    for(i = 0; i < 2*M_PI; i += 0.001) {
        x = 200 * cos(i);
        y = 200 * sin(i);
        glVertex2i(x, y);
    }
    glEnd();
    glFlush();
        glViewport(0, 0, basics.window_dimensions.width, basics.window_dimensions.height);
        
        glClearColor(1.f, 0.f, 1.f, 0.f);
        
        glClear(GL_COLOR_BUFFER_BIT);

        SDL_GL_SwapWindow(basics.window);
    }
    return error;
}

int main (int argument_count, char **argument_vector) {
    error_t error = 0;
    error = programLoop();
    return error;
}