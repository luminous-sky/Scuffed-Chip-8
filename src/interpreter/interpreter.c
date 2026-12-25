#include "interpreter.h"

#include "../chip8.h"
#include <stdbool.h>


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
        case 0x1:
            if (jump(cpu, opcode & 0x0FFF)) return false;
            break;
        case 0x2:
            if (call(cpu, opcode & 0x0FFF)) return false;
            break;
        case 0xB:
            if (jump(cpu, (opcode & 0x0FFF) + (cpu -> v[0]))) return false;
            break;
    }

    return true;
}
