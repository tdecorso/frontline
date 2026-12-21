#include <stdio.h>
#include "framebuffer.h"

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

    SDL_Surface *surface = SDL_GetWindowSurface(window);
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

    int x = SCREEN_WIDTH / 2;
    int y = SCREEN_HEIGHT / 2;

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


        framebuffer_draw_line(&fb, x - 50, y - 50, x - 50, y + 50, FG_COLOR);
        framebuffer_draw_line(&fb, x - 50, y - 50, x + 50, y - 50, FG_COLOR);
        framebuffer_draw_line(&fb, x - 50, y + 50, x + 50, y + 50, FG_COLOR);
        framebuffer_draw_line(&fb, x + 50, y - 50, x + 50, y + 50, FG_COLOR);
        framebuffer_draw_line(&fb, x + 50, y + 50, x, y, FG_COLOR);
        framebuffer_draw_line(&fb, x - 50, y - 50, x, y, FG_COLOR);
        framebuffer_draw_line(&fb, x - 50, y + 50, x, y, FG_COLOR);
        framebuffer_draw_line(&fb, x + 50, y - 50, x, y, FG_COLOR);

        framebuffer_blit_on_sdl_surface(&fb, surface);
        SDL_UpdateWindowSurface(window);
    }

    SDL_DestroySurface(surface);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
