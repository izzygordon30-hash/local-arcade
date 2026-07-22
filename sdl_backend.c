#include <stdlib.h>
#include "sdl_backend.h"
#include "chip8.h"



// # Init
int sdl_backend_init(SDL_Backend* sdl) {

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        return 0;
    }

    sdl -> window = SDL_CreateWindow(
        "CHIP-8 Emulator",
        640,
        320,
        0
    );

    if (!sdl->window )
        return 0;
    
    sdl -> renderer = SDL_CreateRenderer(
        sdl->window,
        NULL
    );

    if (!sdl->renderer )
        return 0;

    sdl -> texture = SDL_CreateTexture(
        sdl -> renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        CHIP8_WIDTH,
        CHIP8_HEIGHT
    );

    return 1;
}

void sdl_backend_draw(SDL_Backend* sdl, Chip8* chip) {
    for (int i = 0; i < CHIP8_WIDTH * CHIP8_HEIGHT; i++) {
        if (chip -> display[i]) {
            sdl -> pixels[i] = 0xFFFFFFFF; // White
        }
        else {
            sdl -> pixels[i] = 0x00000000; // black
        }
    }

    SDL_UpdateTexture(
        sdl -> texture,
        NULL,
        sdl->pixels,
        CHIP8_WIDTH * sizeof(uint32_t)
    );

    SDL_RenderClear(sdl -> renderer);

    SDL_RenderTexture(
        sdl->renderer,
        sdl->texture,
        NULL,
        NULL
    );

    SDL_RenderPresent(sdl -> renderer);


}

void sdl_backend_events(Chip8* chip) {

    SDL_Event event;

    while(SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            exit(0);
        }

        if (event.type == SDL_EVENT_KEY_DOWN) {

            switch(event.key.key) {
                case SDLK_1: chip->keypad[0x1] = 1; break;
                case SDLK_2: chip->keypad[0x2] = 1; break;
                case SDLK_3: chip->keypad[0x3] = 1; break;
                case SDLK_4: chip->keypad[0xC] = 1; break;

                case SDLK_Q: chip->keypad[0x4] = 1; break;
                case SDLK_W: chip->keypad[0x5] = 1; break;
                case SDLK_E: chip->keypad[0x6] = 1; break;
                case SDLK_R: chip->keypad[0xD] = 1; break;
            }
        }
        if (event.type == SDL_EVENT_KEY_UP) {
            switch(event.key.key) {
                case SDLK_1: chip->keypad[0x1] = 0; break;
                case SDLK_2: chip->keypad[0x2] = 0; break;
                case SDLK_3: chip->keypad[0x3] = 0; break;
                case SDLK_4: chip->keypad[0xC] = 0; break;
            }
        }
    }
}

void sdl_draw_callback(void* userdata) {
    SDL_Context* ctx = userdata;

    sdl_backend_draw(
        ctx->sdl,
        ctx->chip
    );
}

void sdl_beep_callback(void* userdata) {
    SDL_Context* ctx = userdata;

    SDL_Log("BEEP!");
}
