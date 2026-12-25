#include <stdio.h>

#include "chip8.h"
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

    Chip8Cpu cpu = {};
    initChip8Cpu(&cpu);

    fread(cpu.memory, filesize, 1, game);
    fclose(game);


    for (int i = 0; i < filesize; i += OPCODE_SIZE) {
        printf("%04x\t%04x\t", i, (cpu.memory[i] << 8) | cpu.memory[i+1]);
        print_opcode((cpu.memory[i] << 8) | cpu.memory[i+1]);
    }


    deinitChip8Cpu(&cpu);

    return 0;
}
