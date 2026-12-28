#ifndef CHIP8_H
#define CHIP8_H

#include "sprites.h"

#include <stdio.h>

#define STACK_SIZE 16
#define MEMORY_SIZE 4096
#define RESERVED_SIZE 512

// The original display size was 64x32 pixels
#define WIDTH 64
#define HEIGHT 32
#define DISPLAY_SIZE WIDTH*HEIGHT

typedef struct Chip8Cpu {
    // Memory
    unsigned char *memory;
    unsigned short stack[STACK_SIZE];
    unsigned char display[DISPLAY_SIZE];
    unsigned char displayUpdated;

    unsigned short spriteOffsets[NUM_SPRITES];
    
    unsigned char input;
    unsigned char waitingForInput;

    // Internal registers
    unsigned short pc;
    short sp;

    // Registers
    unsigned char v[16];
    unsigned char delayTimer;
    unsigned char soundTimer;
    unsigned short i;
} Chip8Cpu;

void initChip8Cpu(Chip8Cpu *cpu);
void deinitChip8Cpu(Chip8Cpu *cpu);

int loadChip8File(Chip8Cpu *cpu, FILE *file);

int pushStack(Chip8Cpu *cpu, unsigned short val);
int popStack(Chip8Cpu *cpu, unsigned short *val);
int jump(Chip8Cpu *cpu, unsigned short target);
int call(Chip8Cpu *cpu, unsigned short target);

int add(unsigned char val1, unsigned char val2, unsigned char *res);
int subtract(unsigned char val1, unsigned char val2, unsigned char *res);

#endif
