#ifndef SDL_BACKEND_H
#define SDL_BACKEND_H

#include <SDL3/SDL.h>
#include "chip8.h"

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;

    uint32_t pixels[CHIP8_WIDTH * CHIP8_HEIGHT];
} SDL_Backend;

typedef struct {
    SDL_Backend* sdl;
    Chip8* chip;
} SDL_Context;

int sdl_backend_init(SDL_Backend* sdl);
void sdl_backend_draw(SDL_Backend* sdl, Chip8* chip);
void sdl_backend_events(Chip8* chip);
void sdl_draw_callback(void* userdata);
void sdl_beep_callback(void* userdata);

#endif