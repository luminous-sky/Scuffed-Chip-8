#ifndef INPUT_H
#define INPUT_H

#include <SDL3/SDL_scancode.h>

#define NUM_INPUTS 16

extern const int INPUT_MAP[NUM_INPUTS];

unsigned short getInputMask(SDL_Scancode scancode);

#endif
