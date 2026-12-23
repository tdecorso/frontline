#pragma once
#include <stdlib.h>
#include <SDL3/SDL.h>

#define   RED 0xFFFF0000
#define GREEN 0xFF00FF00
#define  BLUE 0xFF0000FF

struct framebuffer {
    uint32_t *pixels;
    size_t w;
    size_t h;
};

bool framebuffer_init(struct framebuffer *fb, size_t width, size_t height);
void framebuffer_put(struct framebuffer *fb, int x, int y, uint32_t color);
void framebuffer_fill(struct framebuffer *fb, uint32_t color);
void framebuffer_draw_line(struct framebuffer *fb, int x1, int y1, int x2, int y2, uint32_t color);
void framebuffer_draw_triangle(struct framebuffer *fb, int x1, int y1, int x2, int y2, int x3, int y3, uint32_t c1, uint32_t c2, uint32_t c3);
void framebuffer_blit_on_sdl_surface(struct framebuffer *fb, SDL_Surface *surface);
