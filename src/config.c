#include "config.h"
#include "input.h"

#include <stdio.h>

#include <SDL3/SDL_scancode.h>

unsigned int readInt(FILE *file) {
    unsigned int res = 0;
    for (int i = 0; i < sizeof(unsigned int); i++) {
        char byte = fgetc(file);
        if (byte == EOF) break;

        res <<= 8;
        res |= byte;
    }

    return res;
}

void loadConfig(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) return;
    
    int eof = 0;

    // Rebindings or 0 to use default binds
    for (int i = 0; i < NUM_INPUTS; i++) {
        unsigned int rebind = readInt(file);
        if (rebind) {
            inputMap[i] = (SDL_Scancode) rebind;
        }

        if (feof(file)) {
            eof = 1;
            break;
        }
    }

    if (eof) {
        fclose(file);
        return;
    }

    fclose(file);
}


void writeInt(FILE *file, unsigned int data) {
    for (int i = sizeof(unsigned int) - 1; i >= 0; i--) {
        char byte = (data >> 8*i) & 0xFF;
        fputc(byte, file);
    }
}

void writeConfig(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) return;

    // Rebindings or 0 to use default binds
    for (int i = 0; i < NUM_INPUTS; i++) {
        unsigned int bind = inputMap[i];
        writeInt(file, bind);
    }

    fclose(file);
}
