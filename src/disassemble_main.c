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

    Chip8Cpu cpu = {};
    initChip8Cpu(&cpu);
    
    int filesize = loadChip8File(&cpu, game);
    if (filesize <= 0) {
        printf("Failed to load %s\n", argv[1]);
        return 1;
    }

    fclose(game);


    for (int i = RESERVED_SIZE; i < RESERVED_SIZE+filesize; i += OPCODE_SIZE) {
        printf("%04x\t%04x\t", i, (cpu.memory[i] << 8) | cpu.memory[i+1]);
        print_opcode((cpu.memory[i] << 8) | cpu.memory[i+1]);
    }


    deinitChip8Cpu(&cpu);

    return 0;
}
