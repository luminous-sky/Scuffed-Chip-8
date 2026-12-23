#ifndef DISASSEMBLE_H
#define DISASSEMBLE_H

// All Chip-8 opcodes are 2 bytes long
extern int OPCODE_SIZE;

void print_opcode(unsigned short opcode);

#endif
