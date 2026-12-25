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
    bool registerI = false;
    switch (opcode >> 12) {
        case 0xA:
            registerI = true;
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
        case 0xC:
            immediate = true;
            buf += sprintf(buf, "rnd");
            break;
        default:
            valid = false;
            buf += sprintf(buf, "invalid");
            break;
    }

    if (!valid) return;
    if (immediate) {
        if (registerI) {
            sprintf(buf, "\t%%i,$%x", data);
        } else {
            sprintf(buf, "\t%%v%d,$%x", x, data);
        }
        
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

    bool registerV0 = false;
    bool valid = true;
    switch (opcode >> 12) {
        case 0xB:
            registerV0 = true;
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

    if (registerV0) {
        sprintf(buf, "\t%%v0,$%x", dst);
    } else {
        sprintf(buf, "\t$%x", dst);
    }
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
        case 0x9: {
            useRegister = true;
            buf += sprintf(buf, "sne");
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


void hardware(unsigned short opcode, char *buf) {
    unsigned short x = (opcode >> 8) & 0xF;

    switch (opcode >> 12) {
        case 0xD: {
            unsigned short y = (opcode >> 4) & 0xF;
            unsigned short len = opcode & 0xF;

            sprintf(buf, "drw\t%%v%d,%%v%d,$%x", x, y, len);
            break;
        }
        case 0xE: {
            switch (opcode & 0xFF) {
                case 0x9E: {
                    sprintf(buf, "skp\t%%v%d", x);
                    break;
                }
                case 0xA1: {
                    sprintf(buf, "sknp\t%%v%d", x);
                    break;
                }
                default: {
                    sprintf(buf, "invalid");
                    break;
                }
            }
        }
        break;
        default: {
            sprintf(buf, "invalid");
            break;
        }
    }
}


void hardware_assignment(unsigned short opcode, char *buf) {
    unsigned short x = (opcode >> 8) & 0xF;

    switch (opcode & 0xFF) {
        case 0x07: {
            buf += sprintf(buf, "ld\t%%v%d,%%dt", x);
            break;
        }
        case 0x0A: {
            buf += sprintf(buf, "ld\t%%v%d,%%k", x);
            break;
        }
        case 0x65: {
            buf += sprintf(buf, "ld\t%%v%d,[%%i]", x);
            break;
        }
        case 0x15: {
            buf += sprintf(buf, "ld\t%%dt,%%v%d", x);
            break;
        }
        case 0x18: {
            buf += sprintf(buf, "ld\t%%st,%%v%d", x);
            break;
        }
        case 0x1E: {
            buf += sprintf(buf, "add\t%%i,%%v%d", x);
            break;
        }
        case 0x29: {
            buf += sprintf(buf, "ld\t%%f,%%v%d", x);
            break;
        }
        case 0x33: {
            buf += sprintf(buf, "ld\t%%b,%%v%d", x);
            break;
        }
        case 0x55: {
            buf += sprintf(buf, "ld\t[%%i],%%v%d", x);
            break;
        }
        default: {
            sprintf(buf, "invalid");
            break;
        }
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
        case 0xB:
            control(opcode, buf);
            break;
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x9:
            compare(opcode, buf);
            break;
        case 0x6:
        case 0x7:
        case 0x8:
        case 0xA:
        case 0xC:
            alu(opcode, buf);
            break;
        case 0xD:
        case 0xE:
            hardware(opcode, buf);
            break;
        case 0xF:
            hardware_assignment(opcode, buf);
            break;
    }

    printf("%s\n", buf);
}
