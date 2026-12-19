#include "framebuffer.h"

bool framebuffer_init(struct framebuffer *fb, size_t width, size_t height) {
    if (!fb) return true;
    fb->pixels = malloc(sizeof(uint32_t) * width * height);
    if (!fb->pixels) {
        return true;
    }
    fb->w = width;
    fb->h = height;
    return false;
}

void framebuffer_fill(struct framebuffer *fb, uint32_t color) {
    if (!fb) return;
    size_t total_size = fb->w * fb->h;
    for (size_t i = 0; i < total_size; ++i) {
        fb->pixels[i] = color;
    }
}

void framebuffer_blit_on_sdl_surface(struct framebuffer *fb, SDL_Surface *surface) {
    if (!fb || !surface) return;
    size_t total_size = surface->pitch * surface->h;
    memcpy(surface->pixels, fb->pixels, total_size);
}
