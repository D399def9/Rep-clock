#include <SDL3/SDL.h>
#include <stdio.h>

int main(void)
{

    bool Work = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_CAMERA | SDL_INIT_AUDIO);

    if (Work == false) {
        printf("Error: %s\n", SDL_GetError());
        return 1;
    }


    SDL_Window *window;
    SDL_Renderer *renderer;

    bool Windowok = SDL_CreateWindowAndRenderer("RepClock", 640, 480, 0, &window, &renderer);

    if (Windowok == false) {
        printf("Window error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
     int count = 0 ; 
     SDL_CameraID *cameras = SDL_GetCameras(&count);

    bool running = true;

    while (running == true) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);   // blue
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }


    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}