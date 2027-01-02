#include <stdio.h>
#include <stdlib.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>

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


typedef struct Data {
    SDL_Window *window;
    SDL_Surface *windowSurface;
    SDL_Surface *drawSurface;

    int cpuInit;
    Chip8Cpu cpu;

    unsigned long long prevTime;
    unsigned long long elapsed;
} Data;


SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
    if (argc < 1 || argc > 2) {
        printf("Usage:\n");
        printf("\t./Chip8\t[file.ch8]\n");
        return SDL_APP_SUCCESS;
    }

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        printf("Failed to initialize SDL\n");
        return SDL_APP_FAILURE;
    }

    // Override configurations as needed
    if (SDL_GetPathInfo("bindings.conf", NULL)) {
        loadConfig("bindings.conf");
    } else {
        // Temporarily write a configuration file
        writeConfig("bindings.conf");
    }

    Data *data = calloc(1, sizeof(Data));
    if (!data) {
        printf("Failed to create data struct\n");
        return SDL_APP_FAILURE;
    }

    *appstate = (void *) data;


    data -> window = SDL_CreateWindow("Chip-8 Interpreter", WIDTH*DISPLAY_SCALE, HEIGHT*DISPLAY_SCALE, 0);
    if (!data -> window) {
        printf("Failed to create SDL window\n");
        return SDL_APP_FAILURE;
    }

    data -> windowSurface = SDL_GetWindowSurface(data -> window);
    if (!data -> windowSurface) {
        printf("Failed to get SDL window surface\n");
        return SDL_APP_FAILURE;
    }

    data -> drawSurface = SDL_CreateSurface(WIDTH*DISPLAY_SCALE, HEIGHT*DISPLAY_SCALE, SDL_PIXELFORMAT_RGBA32);
    if (!data -> drawSurface) {
        printf("Failed to create SDL draw surface\n");
        return SDL_APP_FAILURE;
    }

    bool pathOnHeap = false;
    const char *path = NULL;
    if (argc >= 2) {
        path = argv[1];
    } else {
        pathOnHeap = true;
        SDL_ShowOpenFileDialog(
            &openFile,
            &path, data -> window,
            filters, 2,
            "./", false
        );
        
        bool exiting = false;

        while (!path) {
            SDL_Event event = {};
            while (SDL_PollEvent(&event)) {
                switch (event.type) {
                    case SDL_EVENT_QUIT:
                        exiting = true;
                        break;
                }
            }
        }
        
        if (exiting || !path || path[0] == '\0') {
            if (path) free((char *) path);
            return SDL_APP_SUCCESS;
        }
    }

    FILE *game = fopen(path, "rb");
    if (pathOnHeap) free((char *) path);

    if (!game) {
        printf("Failed to open %s\n", path);
        return SDL_APP_FAILURE;
    }

    initChip8Cpu(&data -> cpu);
    data -> cpuInit = 1;
    
    int filesize = loadChip8File(&data -> cpu, game);
    fclose(game);

    if (filesize <= 0) {
        printf("Failed to load %s\n", path);
        return SDL_APP_FAILURE;
    }


    data -> prevTime = SDL_GetTicksNS();
    data -> elapsed = 0;

    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppIterate(void *appstate) {
    Data *data = (Data *) appstate;
    Chip8Cpu *cpu = &(data -> cpu);

    unsigned int *drawPixels = data -> drawSurface -> pixels;
    if (!drawPixels) {
        printf("Failed to get surface pixels\n");
        return SDL_APP_FAILURE;
    }

    unsigned long long curTime = SDL_GetTicksNS();
    data -> elapsed += (curTime - data -> prevTime);
    data -> prevTime = curTime;

    if (data -> elapsed >= (1e9 / 60)) {
        data -> elapsed -= (1e9 / 60);

        if (cpu -> delayTimer) cpu -> delayTimer--;
        if (cpu -> soundTimer) {
            // Play buzzer sound
            cpu -> soundTimer--;
        }
    }


    if (!nextInstruction(cpu)) {
        printf("Invalid instruction\n");
        printf("Current address: %x\n", cpu -> pc);
        return SDL_APP_FAILURE;
    }

    if (cpu -> displayUpdated) {
        cpu -> displayUpdated = 0;

        unsigned int pixelPitch = (data -> drawSurface -> pitch) / sizeof(unsigned int);
        for (int r = 0; r < HEIGHT; r++) {
            unsigned int *row = drawPixels + (r*DISPLAY_SCALE) * pixelPitch;
            
            for (int c = 0; c < WIDTH; c++) {
                unsigned int fillColor = 0;
                if (cpu -> display[r*WIDTH + c]) {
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

        SDL_BlitSurface(data -> drawSurface, NULL, data -> windowSurface, NULL);
        SDL_UpdateWindowSurface(data -> window);
    }

    SDL_Event stallEvent = {};
    while (cpu -> waitingForInput) {
        do {
            SDL_WaitEvent(&stallEvent);
        } while (stallEvent.type != SDL_EVENT_KEY_DOWN && stallEvent.type != SDL_EVENT_QUIT);

        if (stallEvent.type == SDL_EVENT_QUIT) {
            return SDL_APP_SUCCESS;
        }

        unsigned short mask = getInputMask(stallEvent.key.scancode);
        if (mask) {
            cpu -> input |= mask;
            break;
        }
    }

    SDL_Delay(16);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    Data *data = (Data *) appstate;

    switch (event -> type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
        case SDL_EVENT_KEY_DOWN:
            data -> cpu.input |= getInputMask(event -> key.scancode);
            break;
        case SDL_EVENT_KEY_UP:
            data -> cpu.input ^= getInputMask(event -> key.scancode);
            break;
    }

    return SDL_APP_CONTINUE;
}


void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    Data *data = (Data *) appstate;
    if (!data) return;

    if (data -> cpuInit) {
        deinitChip8Cpu(&data -> cpu);
    }

    if (data -> drawSurface) {
        SDL_DestroySurface(data -> drawSurface);
    }

    if (data -> window) {
        SDL_DestroyWindow(data -> window);
    }

    free(data);
}
