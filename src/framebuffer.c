#include "framebuffer.h"

#define ABS(x) ((x) > 0 ? (x) : -(x))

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

void framebuffer_put(struct framebuffer *fb, int x, int y, uint32_t color) {
    if (!fb) return;
    if (x < 0 || x >= fb->w) return;
    if (y < 0 || y >= fb->h) return;
    fb->pixels[y * fb->w + x] = color;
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

void framebuffer_draw_line(struct framebuffer *fb, int x1, int y1, int x2, int y2, uint32_t color) {
    if (!fb) return;
    int dx = ABS(x2 - x1);
    int dy = ABS(y2 - y1);
    int sx = x2 > x1 ? 1 : -1;
    int sy = y2 > y1 ? 1 : -1;

    int x = x1;
    int y = y1;

    if (dx >= dy) {
        int e = 2 * dy - dx;
        while (1) {
            framebuffer_put(fb, x, y, color);
            if (x == x2 && y == y2) break;
            if (e >= 0) {
                e -= 2 * dx;
                y += sy;
            }
            e += 2 * dy;
            x += sx;
        }
    } else {
        int e = 2 * dx - dy;
        while (1) {
            framebuffer_put(fb, x, y, color);
            if (x == x2 && y == y2) break;
            if (e >= 0) {
                e -= 2 * dy;
                x += sx;
            }
            e += 2 * dx;
            y += sy;
        }
    }
}
