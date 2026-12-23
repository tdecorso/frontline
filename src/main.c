#include <stdio.h>
#include <SDL3/SDL.h>
#include "framebuffer.h"
#include "pipeline.h"

#define SCREEN_WIDTH  800
#define SCREEN_HEIGHT 600
#define BG_COLOR 0xFF202020
#define FG_COLOR 0xFF308030

static struct framebuffer fb;

int main(void) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "Error: could not initialize SDL.\n");
        return 1;
    }
    SDL_Window *window = SDL_CreateWindow("Frontline", SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    if (!window) {
        fprintf(stderr, "Error: could not create SDL window.\n");
        SDL_Quit();
        return 1;
    }

    SDL_Surface *surface = SDL_CreateSurface(SCREEN_WIDTH, SCREEN_HEIGHT, SDL_PIXELFORMAT_ARGB8888);
    if (!surface) {
        fprintf(stderr, "Error: could not get SDL window surface.\n");
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    if (framebuffer_init(&fb, SCREEN_WIDTH, SCREEN_HEIGHT)) {
        fprintf(stderr, "Error: could not initialize framebuffer.\n");
        SDL_DestroySurface(surface);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f,
    };

    viewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 1, &vertices[0], &vertices[1], &vertices[2]);
    viewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 1, &vertices[3], &vertices[4], &vertices[5]);
    viewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 1, &vertices[6], &vertices[7], &vertices[8]);

    bool done = false;
    while (!done) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
                break;
            }
        }
        framebuffer_fill(&fb, BG_COLOR);

        framebuffer_draw_triangle(&fb, vertices[0], vertices[1],
                                       vertices[3], vertices[4],
                                       vertices[6], vertices[7],
                                       RED, GREEN, BLUE);

        framebuffer_blit_on_sdl_surface(&fb, surface);
        SDL_BlitSurface(surface, 0, SDL_GetWindowSurface(window), 0);
        SDL_UpdateWindowSurface(window);
    }

    SDL_DestroySurface(surface);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
