#include <SDL3/SDL.h>
#include <stdio.h>

int main(void)
{
    bool Work = SDL_Init(SDL_INIT_VIDEO);

    if (Work == false) { 
        printf("Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Quit();                             
    return 0;                              
}