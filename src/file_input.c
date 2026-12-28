#include "file_input.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_stdinc.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const SDL_DialogFileFilter filters[NUM_FILTERS] = {
    {"Chip-8 programs", "c8;ch8"},
    {"All files", "*"}
};

void SDLCALL openFile(void *data, const char *const *filelist, int file) {
    const char **path = (const char **) data;

    if (!filelist) {
        printf("Failed to get file list\n");
        return;
    } else if (!(*filelist)) {
        printf("No file selected\n");
        
        // Default path is empty
        char *buf = malloc(1);
        buf[0] = '\0';
        *path = (const char *) buf;
        
        return;
    }

    unsigned long long len = strlen(*filelist);
    
    char *copy = malloc(len + 1);
    copy[len] = '\0';
    strcpy(copy, *filelist);

    *path = (const char *) copy;
}
