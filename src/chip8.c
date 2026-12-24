#include "chip8.h"

#include <stdlib.h>


void initChip8Cpu(Chip8Cpu *cpu) {
    // Memory
    cpu -> memory = calloc(1, MEMORY_SIZE);
    for (int i = 0; i < STACK_SIZE; i++) {
        cpu -> stack[i] = 0xFFFF;
    }

    // Internal registers
    cpu -> pc = 0;
    cpu -> sp = 0;

    // Registers
    for (int i = 0; i < 16; i++) {
        cpu -> v[i] = 0;
    }

    cpu -> delayTimer = 0;
    cpu -> soundTimer = 0;
    cpu -> i = 0;
}

void deinitChip8Cpu(Chip8Cpu *cpu) {
    free(cpu -> memory);
    cpu -> memory = NULL;
}
