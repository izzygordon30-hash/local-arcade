#ifndef CHIP8_CORE_H
#define CHIP8_CORE_H

#include <stdint.h>
#include <stddef.h>

// Display Screen Size
#define CHIP8_WIDTH 64
#define CHIP8_HEIGHT 32


// Backend ---------
typedef void (*DrawFn)(void* userdata);
typedef void (*BeepFn)(void* userdata);

// Function Pointers stores address of functions correlating to these purposes.
typedef struct {
    DrawFn draw; // Needs to Draw Screens
    BeepFn beep; // Needs to make Sound

    void* userdata;
} Chip8_Backend;


// Backend Machine State 
typedef struct Chip8 {
    uint8_t memory[4096]; 

    uint8_t  V[16]; // Register Storage
    uint16_t I; // Index Register. Stores Memory Addresses.
    uint16_t pc; // Program Counter to Execute Commands

    uint16_t stack[16]; // Function Calls. 16 at a time.
    uint8_t  sp; // stack pointer 

    uint8_t  delay_timer; // Delay
    uint8_t  sound_timer; // 

    uint8_t  display[CHIP8_WIDTH * CHIP8_HEIGHT]; // 

    uint16_t keypad[16]; // This specfic device had a 16 key keypad

    uint8_t  draw_flag; // Draw Flag, changes numbers/flags when new screen has to be drawn

    const Chip8_Backend *backend;

} Chip8;

void chip8_init(Chip8* chip, const Chip8_Backend* backend);
int chip8_load_rom(Chip8* chip, const char* filename);
void chip8_cycle(Chip8* chip);
void chip8_decode(Chip8* chip, uint16_t opcode);

#endif