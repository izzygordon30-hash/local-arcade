#include "chip8.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define CHIP8_FONT_START 0x50

static const uint8_t chip8_fontset[80] = {
    // 0
    0xF0, 0x90, 0x90, 0x90, 0xF0,

    // 1
    0x20, 0x60, 0x20, 0x20, 0x70,

    // 2
    0xF0, 0x10, 0xF0, 0x80, 0xF0,

    // 3 
    0xF0, 0x10, 0xF0, 0x10, 0xF0,
};

//## Initiate 
// Initiates a Chip8 machine.
void chip8_init(Chip8* chip, const Chip8_Backend* backend) {

    // Clears the Existing Chip8 object.
    // Similar to creating one in C++.
    memset(chip, 0, sizeof(Chip8)); // Chip8* chip = malloc(sizeof(Chip8)); old school ver.

    chip -> pc = 0x200; // Ready to start excuting commands.

    // Keep Fontset
    memcpy(
        &chip -> memory[0x50],
        chip8_fontset,
        sizeof(chip8_fontset)
    );

    chip -> backend = backend;

}

//## Load ROM
// Reads the ROM.
int chip8_load_rom(Chip8* chip, const char* filename) {

    FILE* file = fopen(filename, "rb"); // Open the File and Read in Binary Mode.

    // If there is no file. return nothing.
    if (!file) {
        return 0;
    }

    size_t bytes_read = fread(
        &chip->memory[0x200], // Where the ROM goes.
        1, // Read it One Byte at a time.
        4096 - 0x200, // Maximum Space - the Space Used
        file // The ROM itself.
    );

    // Close the File.
    fclose(file);


    return bytes_read > 0;

}

void chip8_cycle(Chip8* chip){

    // Operation Code.
    uint16_t opcode;

    // CHIP8 instructions are 2 bytes(16 bits).

    // Our CPU building an Instruction.

    // 1. Get the First Byte from memory[pc] 
    // 2. Move it to the top half or higher 8 bits of the operation code.
    // 3. Read the next byte from PC + 1.
    // 4. Combine them using Bitwise OR (|) into on 16 bit instruction.

    // Fetchs 2 bytes and combines them into one 16 bit intstruction.
    opcode = (chip->memory[chip->pc] << 8) | chip -> memory[chip -> pc + 1]; 
    
    // Move to next instruction @ 0x202
    chip -> pc += 2; 

    switch (opcode & 0xF000) {

        // 00E0 Clear Screen
        // 00EE Return
        case 0x0000:
        {
            switch(opcode & 0x00FF)
            {
                case 0x00E0:
                    memset(chip->display, 0, sizeof(chip->display));
                    chip->draw_flag = 1;
                    break;

                case 0x00EE:
                    chip -> sp--;
                    chip -> pc = chip -> stack[chip -> sp];
                    break;
                }   

            break;
        }

        case 0x1000:
        {
            chip -> pc = opcode & 0x0FFF;
            break;
        }

        case 0x2000:
        {
            uint16_t address = opcode & 0x0FFF;

            chip -> stack[chip -> sp] = chip -> pc;
            chip -> sp++;

            chip -> pc = address;

            break;
        }

        case 0x3000:
        {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t nn = opcode & 0x00FF;

            if (chip -> V[x] == nn)
                chip -> pc += 2; // Move on to the next instruction.

            break;
        }

        case 0x4000: 
        {
            uint8_t x = (opcode & 0x0F00) >> 8;
            uint8_t nn = opcode & 0x00FF;

            if (chip -> V[x] != nn)
                chip -> pc += 2; // Move on to the next instruction.

            break;
        }

        case 0x5000:
        {
            uint8_t x =  (opcode & 0x0F00) >> 8;
            uint8_t y =  (opcode & 0x00F0) >> 4;

            if (chip->V[x] == chip->V[y])
                chip -> pc += 2; // Move on to the next instruction.

            break;
        }

        case 0x6000:
        {
            uint8_t x =  (opcode & 0x0F00) >> 8;
            uint8_t nn =   opcode & 0x00FF;

            chip -> V[x] = nn;  

            break;
        }

        case 0x7000:
        {
            uint8_t x =    (opcode & 0x0F00) >> 8;
            uint8_t nn =   opcode & 0x00FF;

            chip -> V[x] += nn;  

            break;
        }
        case 0x8000:
        {
            uint8_t x =  (opcode & 0x0F00) >> 8;
            uint8_t y =  (opcode & 0x00F0) >> 4;

            switch(opcode & 0x00FF) {

                case 0x0: chip -> V[x] = chip -> V[y]; break;
                case 0x1: chip -> V[x] |= chip -> V[y]; break;
                case 0x2: chip -> V[x] &= chip -> V[y]; break;
                case 0x3: chip -> V[x] ^= chip -> V[y]; break;
                case 0x4: {
                    uint16_t sum = chip -> V[x] + chip -> V[y];

                    chip -> V[0xF]  =  sum > 255;

                    chip -> V[x]    = sum & 0xFF; // Mask

                    break;
                }
                case 0x5: {
                    chip -> V[0xF] = chip->V[x] > chip->V[y];
                    chip -> V[x] -= chip -> V[y]; 
                    break; 
                }
                case 0x6: {
                    chip -> V[0xF] = chip->V[x] & 1;
                    chip -> V[x] >>= 1;
                    break;
                }
                case 0x7: {
                    chip -> V[0xF] = chip->V[y] > chip->V[x];
                    chip -> V[x]   = chip->V[y] - chip->V[x];
                    break;
                }
                case 0xE: {
                    chip -> V[0xF] = (chip->V[x] & 0x80) >> 7;
                    chip -> V[x] <<= 1;
                    break;
                }
            }

            break;
        }
        case 0x9000:
        {
            uint8_t x =  (opcode & 0x0F00) >> 8;
            uint8_t y =  (opcode & 0x00F0) >> 4;

            if (chip->V[x] != chip->V[y])
                chip -> pc += 2; // Move on to the next instruction.

            break;
        }
        case 0xA000:
        {
            chip -> I = opcode & 0x0FFF;
            break;
        }
        case 0xB000:
        {
            chip -> pc = (opcode & 0x0FFF) + chip -> V[0];
            break;
        }
        case 0xC000:
        {
            uint8_t x =  (opcode & 0x0F00) >> 8;
            uint8_t nn =   opcode & 0x00FF;

            chip -> V[x] = (rand() & 0xFF) & nn;  

            break;
        }
        
        case 0xD000:
        {
            uint8_t vx =  (opcode & 0x0F00) >> 8;
            uint8_t vy =  (opcode & 0x00F0) >> 4;
            uint8_t height = opcode & 0x000F;

            uint8_t start_x = chip->V[vx] % CHIP8_WIDTH;
            uint8_t start_y = chip->V[vy] % CHIP8_HEIGHT;
            
            chip->V[0xF] = 0;

            for (int row = 0; row < height; row++) { 
                uint8_t sprite_byte = chip->memory[chip->I + row];

                for (int col = 0; col < 8; col++) {
                    uint8_t sprite_pixel = (sprite_byte >> (7 - col)) & 1;

                    int px = (start_x + col) % CHIP8_WIDTH;
                    int py = (start_x + col) % CHIP8_HEIGHT;
                    int idx = py * CHIP8_WIDTH + px;

                    if (sprite_pixel) {
                        if (chip -> display[idx] == 1) {
                            chip->V[0xF] = 1;
                        }
                        chip->display[idx] ^= 1;
                    }
                }
            }

            chip -> draw_flag = 1;

            break;
        }
        
        case 0xE000:
        {
            uint8_t x =  (opcode & 0x0F00) >> 8;

            switch(opcode & 0x00FF) {
                case 0x9E:
                    if(chip->keypad[chip->V[x]])
                        chip->pc += 2;
                    break;
                case 0xA1:
                    if (!chip->keypad[chip->V[x]]) 
                        chip -> pc += 2;
                    break;
            }

            break;
        }

        case 0xF000:
        {
            uint8_t x =  (opcode & 0x0F00) >> 8;

            switch(opcode & 0x00FF) {
                case 0x7:  chip->V[x] = chip -> delay_timer; break;
                case 0x15: chip -> delay_timer = chip -> V[x]; break;
                case 0x18: chip -> sound_timer = chip -> V[x]; break;
                case 0x1E: chip -> I += chip -> V[x]; break;
                case 0x55: for(int i = 0; i <= x; i++) chip -> memory[chip->I+i] = chip -> V[i]; break;
                case 0x65: for(int i = 0; i <= x; i++) chip -> V[i] = chip -> memory[chip-> I+i]; break;
            }

            break;
        }
    }
}

void chip8_decode(Chip8* chip, uint16_t opcode) {
    
    uint16_t instruction;

    instruction = opcode & 0xF000;

    instruction >>= 12;
}