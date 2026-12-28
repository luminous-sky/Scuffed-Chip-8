#ifndef FILE_INPUT_H
#define FILE_INPUT_H

#include <SDL3/SDL_dialog.h>
#include <SDL3/SDL_stdinc.h>

#define NUM_FILTERS 2

extern const SDL_DialogFileFilter filters[NUM_FILTERS];

void SDLCALL openFile(void *data, const char *const *filelist, int file);

#endif
