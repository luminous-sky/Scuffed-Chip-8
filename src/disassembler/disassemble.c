#include "disassemble.h"

#include <stdio.h>
#include <stdbool.h>

int OPCODE_SIZE = 2;


void alu(unsigned short opcode, char *buf) {
    unsigned short x = (opcode >> 8) & 0xF;
    unsigned short y = (opcode >> 4) & 0xF;

    unsigned char data = opcode & 0xFF;

    bool valid = true;
    bool immediate = false;
    switch (opcode >> 12) {
        case 0x6:
            immediate = true;
            buf += sprintf(buf, "ld");
            break;
        case 0x7:
            immediate = true;
            buf += sprintf(buf, "add");
            break;
        case 0x8:
            break;
        default:
            valid = false;
            buf += sprintf(buf, "invalid");
            break;
    }

    if (!valid) return;
    if (immediate) {
        sprintf(buf, "\t%%v%d,$%x", x, data);
        return;
    }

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

    if (singleRegister) {
        sprintf(buf, "\t%%v%d", x);
    } else {
        sprintf(buf, "\t%%v%d,%%v%d", x, y);
    }
}


void control(unsigned short opcode, char *buf) {
    unsigned short dst = opcode & 0x0FFF;

    bool valid = true;
    switch (opcode >> 12) {
        case 0x1: {
            buf += sprintf(buf, "jp");
            break;
        }
        case 0x2: {
            buf += sprintf(buf, "call");
            break;
        }
        default: {
            valid = false;
            sprintf(buf, "invalid");
            break;
        }
    }

    if (!valid) return;
    sprintf(buf, "\t%x", dst);
}


void compare(unsigned short opcode, char *buf) {
    unsigned short x = (opcode >> 8) & 0xF;
    unsigned short y = (opcode >> 4) & 0xF;
    unsigned char exp = opcode & 0x00FF;

    bool valid = true;
    bool useRegister = false;
    switch (opcode >> 12) {
        case 0x3: {
            buf += sprintf(buf, "se");
            break;
        }
        case 0x4: {
            buf += sprintf(buf, "sne");
            break;
        }
        case 0x5: {
            useRegister = true;
            buf += sprintf(buf, "se");
            break;
        }
        default: {
            valid = false;
            sprintf(buf, "invalid");
            break;
        }
    }

    if (!valid) return;

    if (useRegister) {
        sprintf(buf, "\t%%v%d,%%v%d", x, y);
    } else {
        sprintf(buf, "\t%%v%d,$%x", x, exp);
    }
}


void print_opcode(unsigned short opcode) {
    char buf[32] = {'\0'};

    switch (opcode >> 12) {
        case 0x0: {
            switch (opcode) {
                case 0x00E0:
                    sprintf(buf, "cls");
                    break;
                case 0x00EE:
                    sprintf(buf, "ret");
                    break;
                default:
                    sprintf(buf, "invalid");
                    break;
            }
            break;
        }
        case 0x1:
        case 0x2:
            control(opcode, buf);
            break;
        case 0x3:
        case 0x4:
        case 0x5:
            compare(opcode, buf);
            break;
        case 0x6:
        case 0x7:
        case 0x8:
            alu(opcode, buf);
            break;
    }

    printf("%s\n", buf);
}
