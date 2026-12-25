#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "../chip8.h"
#include <stdbool.h>

int pushStack(Chip8Cpu *cpu, unsigned short val);
int popStack(Chip8Cpu *cpu, unsigned short *val);

bool nextInstruction(Chip8Cpu *cpu);

#endif
