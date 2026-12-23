#include <stdio.h>
#include <SDL3/SDL.h>
#include "framebuffer.h"
#include "gmath.h"
#include "pipeline.h"
#include "vertex.h"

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

    struct vertex vertices[3] = {
        {.pos = {-0.5f, -0.5f, 0.0f, 1.0f}},
        {.pos = { 0.5f, -0.5f, 0.0f, 1.0f}},
        {.pos = { 0.0f,  0.5f, 0.0f, 1.0f}},
    };

    const float fov = 60.0f * (3.14159265f / 180.0f);
    const float aspect = (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT;
    const float near = 0.1f;
    const float far = 100.0f;

    struct mat4 proj = mat4_perspective_projection(fov, aspect, near, far);
    struct mat4 view = mat4_transformation((struct vec3) {0.0f, 0.0f, -3.0f},
                                           (struct vec3) {1.0f, 1.0f, 1.0f});

    bool done = false;
    while (!done) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
                break;
            }
        }

        const float angle = SDL_GetTicks() * 0.001f;
        struct mat4 model = mat4_rotation(angle, (struct vec3) {0.0f, 1.0f, 0.0f});
        struct mat4 mvp = mat4_mult(proj, mat4_mult(view, model));

        struct vec3 screen[3];
        bool visible = true;
        for (size_t i = 0; i < sizeof(vertices) / sizeof(*vertices); i++) {
            struct vec4 clip = mat4_vec4(mvp, vertices[i].pos);
            struct vec3 ndc = {0};
            if (clip_to_ndc(clip, &ndc)) {
                visible = false;
                break;
            }
            screen[i] = viewport(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 1.0f, ndc);
        }

        framebuffer_fill(&fb, BG_COLOR);

        if (visible) {
            framebuffer_draw_triangle(&fb,
                (int) (screen[0].x + 0.5f), (int) (screen[0].y + 0.5f),
                (int) (screen[1].x + 0.5f), (int) (screen[1].y + 0.5f),
                (int) (screen[2].x + 0.5f), (int) (screen[2].y + 0.5f),
                RED, GREEN, BLUE);
        }

        framebuffer_blit_on_sdl_surface(&fb, surface);
        SDL_BlitSurface(surface, 0, SDL_GetWindowSurface(window), 0);
        SDL_UpdateWindowSurface(window);
    }

    free(fb.pixels);
    SDL_DestroySurface(surface);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
