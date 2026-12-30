#include "interpreter.h"

#include "../chip8.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


// Returns how many bytes to increment the program counter
int equal(unsigned char byte1, unsigned char byte2) {
    return 2 * (byte1 == byte2);
}

// Returns how many bytes to increment the program counter
int notEqual(unsigned char byte1, unsigned char byte2) {
    return 2 * (byte1 != byte2);
}


// Returns false when an invalid instruction occurs
bool runAlu(Chip8Cpu *cpu, unsigned short opcode) {
    unsigned char *x = &(cpu -> v[(opcode >> 8) & 0xF]);
    unsigned char *y = &(cpu -> v[(opcode >> 4) & 0xF]);

    switch (opcode & 0xF) {
        case 0x0:
            *x = *y;
            break;
        case 0x1:
            *x |= *y;
            break;
        case 0x2:
            *x &= *y;
            break;
        case 0x3:
            *x ^= *y;
            break;
        case 0x4:
            // VF holds the carry bit
            if (((opcode >> 8) & 0xF) == 0xF) {
                add(*x, *y, x);
            } else {
                cpu -> v[0xF] = add(*x, *y, x);
            }
            break;
        case 0x5:
            // VF holds the positive bit
            if (((opcode >> 8) & 0xF) == 0xF) {
                subtract(*x, *y, x);
            } else {
                cpu -> v[0xF] = subtract(*x, *y, x);
            }
            break;
        case 0x7:
            // VF holds the positive bit
            if (((opcode >> 8) & 0xF) == 0xF) {
                subtract(*y, *x, x);
            } else {
                cpu -> v[0xF] = subtract(*y, *x, x);
            }
            break;
        case 0x6:
            // VF holds the least-significant bit
            cpu -> v[0xF] = (*x & 1);
            *x >>= 1;
            break;
        case 0xE:
            // VF holds the most-significant bit
            cpu -> v[0xF] = (*x >> 7);
            *x <<= 1;
            break;
        default:
            return false;
    }

    return true;
}


// Returns false when an invalid instruction occurs
bool hardwareVars(Chip8Cpu *cpu, unsigned short opcode) {
    unsigned char index = (opcode >> 8) & 0xF;
    unsigned char *x = &(cpu -> v[index]);

    switch (opcode & 0xFF) {
        case 0x07:
            *x = cpu -> delayTimer;
            break;
        case 0x0A:
            // Handle key input
            if (cpu -> waitingForInput == 0) {
                // Workaround to keep the instruction the same
                cpu -> pc -= 2;
                cpu -> waitingForInput = 1;
            } else {
                // Store the lowest-value key
                unsigned short temp = cpu -> input;
                for (int i = 0; i < 16; i++) {
                    if (temp & 0x1) {
                        cpu -> waitingForInput = 0;
                        *x = i;
                        break;
                    }

                    temp >>= 1;
                }
            }
            break;
        case 0x15:
            cpu -> delayTimer = *x;
            break;
        case 0x18:
            cpu -> soundTimer = *x;
            break;
        case 0x1E:
            cpu -> i += *x;
            break;
        case 0x29:
            // Handle sprite
            if (*x > 0xF) {
                return false;
            } else {
                cpu -> i = cpu -> spriteOffsets[*x];
            }
            break;
        case 0x33: {
            // Memory overflow
            if (cpu -> i >= MEMORY_SIZE-2) return false;

            unsigned char temp = *x;
            for (int digit = 2; digit >= 0; digit--) {
                cpu -> memory[cpu -> i+digit] = temp % 10;
                temp /= 10;
            }

            break;
        }
        case 0x55: {
            // Memory overflow
            if (cpu -> i >= MEMORY_SIZE - index) return false;

            for (int offset = 0; offset <= index; offset++) {
                cpu -> memory[cpu -> i] = cpu -> v[offset];
                cpu -> i++;
            }

            break;
        }
        case 0x65: {
            // Memory overflow
            if (cpu -> i >= MEMORY_SIZE - index) return false;

            for (int offset = 0; offset <= index; offset++) {
                cpu -> v[offset] = cpu -> memory[cpu -> i];
                cpu -> i++;
            }

            break;
        }
        default:
            return false;
    }

    return true;
}


// Returns false when an invalid instruction occurs
bool nextInstruction(Chip8Cpu *cpu) {
    if (cpu -> pc >= MEMORY_SIZE) return false;
    
    // Default offset to next instruction
    int nextOffset = 2;

    unsigned short opcode = ((cpu -> memory[cpu -> pc]) << 8) | (cpu -> memory[cpu -> pc+1]);
    switch (opcode >> 12) {
        case 0x0: {
            switch (opcode) {
                case 0x00E0:
                    // Clear display
                    memset(cpu -> display, 0, DISPLAY_SIZE);
                    cpu -> displayUpdated = 1;
                    break;
                case 0x00EE:
                    if (popStack(cpu, &(cpu -> pc))) return false;
                    nextOffset = 0;
                    break;
                default:
                    return false;
            }
            break;
        }

        // Control instructions
        case 0x1:
            if (jump(cpu, opcode & 0x0FFF)) return false;
            nextOffset = 0;
            break;
        case 0x2:
            if (call(cpu, opcode & 0x0FFF)) return false;
            nextOffset = 0;
            break;
        case 0xB:
            if (jump(cpu, (opcode & 0x0FFF) + (cpu -> v[0]))) return false;
            nextOffset = 0;
            break;
        
        // Immediate comparisons
        case 0x3:
            cpu -> pc += equal(
                cpu -> v[(opcode >> 8) & 0xF],
                opcode & 0xFF
            );
            break;
        case 0x4:
            cpu -> pc += notEqual(
                cpu -> v[(opcode >> 8) & 0xF],
                opcode & 0xFF
            );
            break;
        
        // Register comparisons
        case 0x5:
            cpu -> pc += equal(
                cpu -> v[(opcode >> 8) & 0xF],
                cpu -> v[(opcode >> 4) & 0xF]
            );
            break;
        case 0x9:
            cpu -> pc += notEqual(
                cpu -> v[(opcode >> 8) & 0xF],
                cpu -> v[(opcode >> 4) & 0xF]
            );
            break;
        
        // Set registers with immediate values
        case 0x6:
            cpu -> v[(opcode >> 8) & 0xF] = (opcode & 0xFF);
            break;
        case 0xA:
            cpu -> i = (opcode & 0x0FFF);
            break;

        case 0x7:
            cpu -> v[(opcode >> 8) & 0xF] += (opcode & 0xFF);
            break;
        case 0x8:
            if (!runAlu(cpu, opcode)) return false;
            break;
        
        case 0xC: {
            // Temporary random number
            unsigned char random = rand() % 256;
            cpu -> v[(opcode >> 8) & 0xF] = random & (opcode & 0xFF);
            break;
        }
        
        case 0xD: {
            // Draw to display
            int xPos = cpu -> v[(opcode >> 8) & 0xF];
            int yPos = cpu -> v[(opcode >> 4) & 0xF];

            int overwrite = 0;
            int len = opcode & 0xF;
            for (int offset = 0; offset < len; offset++) {
                int y = (yPos + offset) % HEIGHT;
                
                unsigned char *row = cpu -> display + (y*WIDTH);
                unsigned char data = cpu -> memory[cpu -> i + offset];

                for (int bit = 0; bit < 8; bit++) {
                    unsigned char *pixelPos = row + ((xPos + bit) % WIDTH);
                    unsigned char pixel = (data >> (7 - bit)) & 0x1;
                    
                    // VF is set when data is overwritten
                    if (pixel && *pixelPos) {
                        overwrite = 1;
                    }
                    
                    // Set display pixel if the bit is set
                    *pixelPos ^= 0xFF * pixel;
                }
            }
            cpu -> v[0xF] = overwrite;

            cpu -> displayUpdated = 1;
            break;
        }
        case 0xE: {
            unsigned char x = cpu -> v[(opcode >> 8) & 0xF];

            // Handle keyboard input
            switch (opcode & 0xFF) {
                case 0x9E:
                    // Skip if key pressed
                    cpu -> pc += 2 * ((cpu -> input >> x) & 0x1);
                    break;
                case 0xA1:
                    // Skip if key is not pressed
                    cpu -> pc += 2 * (~(cpu -> input >> x) & 0x1);
                    break;
                default:
                    return false;
            }
            break;
        }
        case 0xF:
            if (!hardwareVars(cpu, opcode)) return false;
            break;
    }

    cpu -> pc += nextOffset;

    return true;
}
