#include "disassemble.h"

#include <stdio.h>
#include <stdbool.h>

int OPCODE_SIZE = 2;


void alu(unsigned short opcode, char *buf) {
    bool valid = true;
    bool singleRegister = false;
    switch (opcode & 0xF) {
        case 0x0:
            buf += sprintf(buf, "ld");
            break;
        case 0x1:
            buf += sprintf(buf, "or");
            break;
        case 0x2:
            buf += sprintf(buf, "and");
            break;
        case 0x3:
            buf += sprintf(buf, "xor");
            break;
        case 0x4:
            buf += sprintf(buf, "add");
            break;
        case 0x5:
            buf += sprintf(buf, "sub");
            break;
        case 0x6:
            singleRegister = true;
            buf += sprintf(buf, "shr");
            break;
        case 0x7:
            buf += sprintf(buf, "subn");
            break;
        case 0xE:
            singleRegister = true;
            buf += sprintf(buf, "shl");
            break;
        default:
            valid = false;
            sprintf(buf, "invalid");
            break;
    }
    
    if (!valid) return;

    unsigned short x = (opcode >> 8) & 0xF;
    unsigned short y = (opcode >> 4) & 0xF;

    if (singleRegister) {
        sprintf(buf, "\t%%v%d", x);
    } else {
        sprintf(buf, "\t%%v%d,%%v%d", x, y);
    }

}

void print_opcode(unsigned short opcode) {
    char buf[32] = {'\0'};

    switch (opcode >> 12) {
        case 0x8:
            alu(opcode, buf);
            break;
    }

    printf("%s\n", buf);
}
