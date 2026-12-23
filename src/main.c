#include <stdio.h>
#include <stdlib.h>

#include "disassembler/disassemble.h"

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage:\n");
        printf("\t./Chip8\tfile.ch8\n");
        return 0;
    }

    FILE *game = fopen(argv[1], "rb");
    if (!game) {
        printf("Failed to open %s\n", argv[1]);
        return 1;
    }


    fseek(game, 0, SEEK_END);
    int filesize = ftell(game);
    fseek(game, 0, SEEK_SET);

    unsigned short *data = malloc(filesize);
    fread(data, filesize, 1, game);
    fclose(game);


    for (int i = 0; i < filesize / OPCODE_SIZE; i++) {
        printf("%04x\t%04x\t", i, data[i]);
        print_opcode(data[i]);
    }


    free(data);

    return 0;
}
