#include <stdio.h>
#include <stdlib.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_dialog.h>
#include <SDL3/SDL_filesystem.h>

#include "file_input.h"
#include "config.h"

#include "chip8.h"
#include "input.h"
#include "interpreter/interpreter.h"
#include "disassembler/disassemble.h"

#define DISPLAY_SCALE 10


int main(int argc, char **argv) {
    if (argc < 1 || argc > 2) {
        printf("Usage:\n");
        printf("\t./Chip8\t[file.ch8]\n");
        return 0;
    }

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        printf("Failed to initialize SDL\n");
        return 1;
    }

    // Override configurations as needed
    if (SDL_GetPathInfo("bindings.conf", NULL)) {
        loadConfig("bindings.conf");
    } else {
        // Temporarily write a configuration file
        writeConfig("bindings.conf");
    }

    SDL_Window *window = SDL_CreateWindow("Chip-8 Interpreter", WIDTH*DISPLAY_SCALE, HEIGHT*DISPLAY_SCALE, 0);
    if (!window) {
        printf("Failed to create SDL window\n");
        return 1;
    }

    SDL_Surface *windowSurface = SDL_GetWindowSurface(window);
    if (!windowSurface) {
        printf("Failed to get SDL window surface\n");
        SDL_DestroyWindow(window);
        return 1;
    }

    SDL_Surface *drawSurface = SDL_CreateSurface(WIDTH*DISPLAY_SCALE, HEIGHT*DISPLAY_SCALE, SDL_PIXELFORMAT_RGBA32);
    if (!drawSurface) {
        printf("Failed to create SDL draw surface\n");
        SDL_DestroyWindow(window);
        return 1;
    }

    unsigned int *drawPixels = drawSurface -> pixels;
    if (!drawPixels) {
        printf("Failed to get surface pixels\n");
        SDL_DestroyWindow(window);
        SDL_DestroySurface(drawSurface);
        return 1;
    }

    bool pathOnHeap = false;
    const char *path = NULL;
    if (argc >= 2) {
        path = argv[1];
    } else {
        pathOnHeap = true;
        SDL_ShowOpenFileDialog(&openFile, &path, window, filters, 2, "./", false);
        
        int exiting = 0;

        while (!path) {
            SDL_Event event = {};
            while (SDL_PollEvent(&event)) {
                switch (event.type) {
                    case SDL_EVENT_QUIT:
                        exiting = 1;
                        break;
                }
            }

            if (exiting) break;
        }
        
        if (exiting || !path || path[0] == '\0') {
            if (path) free((char *) path);

            SDL_DestroySurface(drawSurface);
            SDL_DestroyWindow(window);
            SDL_Quit();

            return 0;
        }
    }

    FILE *game = fopen(path, "rb");
    if (!game) {
        printf("Failed to open %s\n", path);
        if (pathOnHeap) free((char *) path);
        return 1;
    }

    Chip8Cpu cpu = {};
    initChip8Cpu(&cpu);
    
    int filesize = loadChip8File(&cpu, game);
    if (filesize <= 0) {
        printf("Failed to load %s\n", path);
        if (pathOnHeap) free((char *) path);
        return 1;
    }

    fclose(game);
    if (pathOnHeap) free((char *) path);

    int status = 0;
    unsigned int ct = 0;

    unsigned long long prevTime = SDL_GetTicks();
    unsigned long long curTime = SDL_GetTicks();
    unsigned long long elapsed = 0;
    while (true) {
        prevTime = curTime;
        curTime = SDL_GetTicks();
        elapsed += (curTime - prevTime);

        if (elapsed >= 1000) {
            if (cpu.delayTimer) cpu.delayTimer--;
            if (cpu.soundTimer) {
                // Play buzzer sound
                cpu.soundTimer--;
            }
        }

        unsigned short opcode = (cpu.memory[cpu.pc] << 8) | cpu.memory[cpu.pc+1];
        // printf("%d (%x)\t%04x\t", ct, cpu.pc, opcode);
        // print_opcode(opcode);
        ct++;

        if (!nextInstruction(&cpu)) {
            printf("Invalid instruction\n");
            printf("Current address: %x\n", cpu.pc);
            status = 1;
            break;
        }

        if (cpu.displayUpdated) {
            cpu.displayUpdated = 0;

            unsigned int pixelPitch = (drawSurface -> pitch) / sizeof(unsigned int);
            for (int r = 0; r < HEIGHT; r++) {
                unsigned int *row = drawPixels + (r*DISPLAY_SCALE) * pixelPitch;
                
                for (int c = 0; c < WIDTH; c++) {
                    unsigned int fillColor = 0;
                    if (cpu.display[r*WIDTH + c]) {
                        fillColor = 0xFFFFFFFF;
                    } else {
                        fillColor = 0xFF000000;
                    }
                    
                    for (int cOffset = 0; cOffset < DISPLAY_SCALE; cOffset++) {
                        row[c*DISPLAY_SCALE + cOffset] = fillColor;
                    }
                }

                for (int rOffset = 1; rOffset < DISPLAY_SCALE; rOffset++) {
                    memcpy(row + rOffset*pixelPitch, row, WIDTH*DISPLAY_SCALE * sizeof(unsigned int));
                }
            }

            SDL_BlitSurface(drawSurface, NULL, windowSurface, NULL);
            SDL_UpdateWindowSurface(window);
            // printf("Updated display\n");
        }

        int exiting = 0;

        SDL_Event stallEvent = {};
        while (cpu.waitingForInput) {
            do {
                SDL_WaitEvent(&stallEvent);
            } while (stallEvent.type != SDL_EVENT_KEY_DOWN && stallEvent.type != SDL_EVENT_QUIT);

            if (stallEvent.type == SDL_EVENT_QUIT) {
                exiting = 1;
                break;
            }

            unsigned short mask = getInputMask(stallEvent.key.scancode);
            if (mask) {
                cpu.input |= mask;
                break;
            }
        }
        
        SDL_Event event = {};
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    exiting = 1;
                    break;
                case SDL_EVENT_KEY_DOWN: {
                    cpu.input |= getInputMask(event.key.scancode);
                    break;
                }
                case SDL_EVENT_KEY_UP: {
                    cpu.input ^= getInputMask(event.key.scancode);
                    break;
                }
            }
        }

        if (exiting) break;
        SDL_Delay(16);
    }


    deinitChip8Cpu(&cpu);

    SDL_DestroySurface(drawSurface);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return status;
}
