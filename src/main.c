#include <stdio.h>
#include <unistd.h>

#include "chip8.h"
#include "interpreter/interpreter.h"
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

    int status = 0;
    for (int i = 0; i < 10000; i++) {
        unsigned short opcode = (cpu.memory[cpu.pc] << 8) | cpu.memory[cpu.pc+1];
        printf("%d (%x)\t%04x\t", i, cpu.pc, opcode);
        print_opcode(opcode);

        if (!nextInstruction(&cpu)) {
            printf("Invalid instruction\n");
            printf("Current address: %x\n", cpu.pc);
            status = 1;
            break;
        }
        
        usleep(50000);
    }


    deinitChip8Cpu(&cpu);

    return status;
}
