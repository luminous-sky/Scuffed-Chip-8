#include "input.h"

#include <SDL3/SDL_scancode.h>

// The original Chip-8 had a weird keypad, so some interpreters online use this adapted mapping
const int INPUT_MAP[NUM_INPUTS] = {
    SDL_SCANCODE_X,
    SDL_SCANCODE_1,
    SDL_SCANCODE_2,
    SDL_SCANCODE_3,
    SDL_SCANCODE_Q,
    SDL_SCANCODE_W,
    SDL_SCANCODE_E,
    SDL_SCANCODE_A,
    SDL_SCANCODE_S,
    SDL_SCANCODE_D,
    SDL_SCANCODE_Z,
    SDL_SCANCODE_C,
    SDL_SCANCODE_4,
    SDL_SCANCODE_R,
    SDL_SCANCODE_F,
    SDL_SCANCODE_V,
};

// Converts a scancode into its proper input mask
unsigned short getInputMask(SDL_Scancode scancode) {
    unsigned short res = 0;
    
    for (int i = 0; i < NUM_INPUTS; i++) {
        if (scancode != INPUT_MAP[i]) continue;
        res = (1 << i);
        break;
    }

    return res;
}
