#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>

int main (int argc, char* argv[]){
    SDL_Window* ventana = SDL_CreateWindow("Mi ventana",SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 900, 600, 0);
    SDL_Surface* superf = SDL_GetWindowSurface(ventana);


    SDL_UpdateWindowSurface(ventana);

    int app_running = 1;
    while(app_running){
        SDL_Event event;
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                app_running = 0;
            }
        }
        SDL_Delay(100);
    }
}
