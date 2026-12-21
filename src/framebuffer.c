#include "framebuffer.h"
#include <stdint.h>

#define ABS(x) ((x) > 0 ? (x) : -(x))

#define MAX2(a, b) ((a) >= (b) ? (a) : (b))
#define MIN2(a, b) ((a) < (b) ? (a) : (b))

#define MAX3(a, b, c) (MAX2(MAX2((a), (b)), (c)))
#define MIN3(a, b, c) (MIN2(MIN2((a), (b)), (c)))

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

static int cross_product(int x1, int y1, int x2, int y2) {
    return x1 * y2 - y1 * x2;
}

static void unpack_argb32(uint32_t color, uint8_t *r, uint8_t *g, uint8_t *b, uint8_t *a) {
    *a = (color >> 24) & 0xFF;
    *r = (color >> 16) & 0xFF;
    *g = (color >>  8) & 0xFF;
    *b = (color >>  0) & 0xFF;
}

static uint32_t pack_argb32(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    return ((uint32_t)a << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}

static uint8_t float_to_u8(float v) {
    if (v < 0.0f) return 0;
    if (v > 255.0f) return 255;
    return (uint8_t) (v + 0.5f);
}

void framebuffer_draw_triangle(struct framebuffer *fb, int x1, int y1, int x2, int y2, int x3, int y3, uint32_t c1, uint32_t c2, uint32_t c3) {
    if (!fb) return;

    int xmin = MIN3(x1, x2, x3);
    int ymin = MIN3(y1, y2, y3);
    int xmax = MAX3(x1, x2, x3);
    int ymax = MAX3(y1, y2, y3);

    int total_area = cross_product(x2 - x1, y2 - y1, x3 - x1, y3 - y1);
    if (total_area == 0) return;
    float inv_total_area = 1 / (float) total_area;

    uint8_t r1, g1, b1, a1;
    uint8_t r2, g2, b2, a2;
    uint8_t r3, g3, b3, a3;

    unpack_argb32(c1, &r1, &g1, &b1, &a1);
    unpack_argb32(c2, &r2, &g2, &b2, &a2);
    unpack_argb32(c3, &r3, &g3, &b3, &a3);

    for (int py = ymin; py <= ymax; py++) {
        for (int px = xmin; px <= xmax; px++) {
            float w1 = cross_product(x2 - px, y2 - py, x3 - px, y3 - py) * inv_total_area;
            float w2 = cross_product(px - x1, py - y1, x3 - x1, y3 - y1) * inv_total_area;
            float w3 = cross_product(x2 - x1, y2 - y1, px - x1, py - y1) * inv_total_area;

            if ((w1 >= 0 && w2 >= 0 && w3 >= 0) ||
                (w1 <= 0 && w2 <= 0 && w3 <= 0)) {

                uint8_t rp = float_to_u8(r1 * w1 + r2 * w2 + r3 * w3);
                uint8_t gp = float_to_u8(g1 * w1 + g2 * w2 + g3 * w3);
                uint8_t bp = float_to_u8(b1 * w1 + b2 * w2 + b3 * w3);

                uint32_t cp = pack_argb32(rp, gp, bp, 255);

                framebuffer_put(fb, px, py, cp);
            }
        }
    }
}
