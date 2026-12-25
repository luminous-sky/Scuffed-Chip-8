#include "interpreter.h"

#include "../chip8.h"
#include <stdbool.h>


// Returns how many bytes to increment the program counter
int equal(unsigned char byte1, unsigned char byte2) {
    return 2 * (byte1 == byte2);
}

// Returns how many bytes to increment the program counter
int notEqual(unsigned char byte1, unsigned char byte2) {
    return 2 * (byte1 != byte2);
}


// Returns false when an invalid instruction occurs
bool nextInstruction(Chip8Cpu *cpu) {
    if (cpu -> pc >= MEMORY_SIZE) return false;

    unsigned short opcode = cpu -> memory[cpu -> pc];
    switch (opcode >> 12) {
        case 0x0: {
            switch (opcode) {
                case 0x00E0:
                    // Clear display
                    break;
                case 0x00EE:
                    if (popStack(cpu, &(cpu -> pc))) return false;
                    break;
                default:
                    return false;
            }
            break;
        }

        // Control instructions
        case 0x1:
            if (jump(cpu, opcode & 0x0FFF)) return false;
            break;
        case 0x2:
            if (call(cpu, opcode & 0x0FFF)) return false;
            break;
        case 0xB:
            if (jump(cpu, (opcode & 0x0FFF) + (cpu -> v[0]))) return false;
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
    }

    return true;
}
