#include "sdl_backend.h"
#include <SDL3/SDL.h>
#include <stdio.h>

#define CYCLES_PER_FRAME 11 

int main(void) {

    Chip8 chip;
    SDL_Backend sdl;

    if (!sdl_backend_init(&sdl)) {
        SDL_Log("Failed to initialize SDL backend");
        return 1;
    }

    SDL_Context context = {
        .sdl = &sdl,
        .chip = &chip
    };

    Chip8_Backend backend = {
        .draw = sdl_draw_callback,
        .beep = sdl_beep_callback,
        .userdata = &context
    };

    chip8_init(
        &chip,
        &backend
    );

    if (!chip8_load_rom(&chip, "game.ch8")) {
        SDL_Log("Failed to load ROM");
        return 1;
    }

    while(1) {

        sdl_backend_events(&chip);

        for (int i = 0; i < CYCLES_PER_FRAME; i++) {
            chip8_cycle(&chip); 
        }

        if(chip.draw_flag) {
            chip.backend -> draw(chip.backend ->userdata);
            chip.draw_flag = 0;
        }
        SDL_Delay(16); // ~60 frames per/sec (1000ms ? 60 ≈ 16.6ms)
    }

    return 0;
}