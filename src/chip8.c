#include "chip8.h"

#include "sprites.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void initChip8Cpu(Chip8Cpu *cpu) {
    // Memory
    cpu -> memory = calloc(1, MEMORY_SIZE);
    for (int i = 0; i < NUM_SPRITES; i++) {
        unsigned short offset = i*SPRITE_HEIGHT;
        memcpy(cpu -> memory + offset, sprites[i], SPRITE_HEIGHT);
        cpu -> spriteOffsets[i] = offset;
    }

    cpu -> input = 0;
    cpu -> waitingForInput = 0;

    for (int i = 0; i < STACK_SIZE; i++) {
        cpu -> stack[i] = 0xFFFF;
    }

    memset(cpu -> display, 0, DISPLAY_SIZE);
    cpu -> displayUpdated = 0;

    // Internal registers
    cpu -> pc = RESERVED_SIZE;
    cpu -> sp = -1;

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


int loadChip8File(Chip8Cpu *cpu, FILE *file) {
    if (!file) return -1;

    fseek(file, 0, SEEK_END);
    int filesize = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (filesize >= MEMORY_SIZE - RESERVED_SIZE) return -1;
    if (!fread(cpu -> memory + RESERVED_SIZE, filesize, 1, file)) return -1;
    return filesize;
}


int pushStack(Chip8Cpu *cpu, unsigned short val) {
    // Stack overflow
    if (cpu -> sp >= STACK_SIZE-1) return -1;

    cpu -> sp++;
    cpu -> stack[cpu -> sp] = val;
    return 0;
}

int popStack(Chip8Cpu *cpu, unsigned short *val) {
    // Stack underflow
    if (cpu -> sp < 0) return -1;

    *val = cpu -> stack[cpu -> sp];
    cpu -> sp--;
    return 0;
}


int jump(Chip8Cpu *cpu, unsigned short target) {
    // Invalid address
    if (target >= MEMORY_SIZE) return -1;

    cpu -> pc = target;
    return 0;
}

int call(Chip8Cpu *cpu, unsigned short target) {
    int res = pushStack(cpu, cpu -> pc + 2);
    if (res) return res;

    return jump(cpu, target);
}


// Adds two values and returns the carry bit
int add(unsigned char val1, unsigned char val2, unsigned char *res) {
    *res = val1 + val2;
    return (*res < val1);
}

// Subtracts two values and returns if the result was positive
int subtract(unsigned char val1, unsigned char val2, unsigned char *res) {
    *res = val1 - val2;
    return (val1 > val2);
}
