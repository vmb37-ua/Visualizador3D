#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <math.h>

#define PI 3.141592

typedef struct{
    float x;
    float y;
}TPunto2D;

typedef struct{
    float x;
    float y;
    float z;
}TPunto3D;

void rotar(TPunto3D* punto, float anguloX){
    float x = punto->x;
    float y = punto->y;
    float z = punto->z;

    punto->x = x;
    punto->y = (cos(anguloX)*y-sin(anguloX)*z);
    punto->z = (sin(anguloX)*y+cos(anguloX)*z);
}

void dibujarLinea(TPunto2D inicio, TPunto2D fin, SDL_Surface* superf){
    SDL_Rect* pixel = &(SDL_Rect){100, 100, 1, 1};
    
    int x0 = inicio.x;
    int y0 = inicio.y;
    int x1 = fin.x;
    int y1 = fin.y;

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx, sy;
    if (x0 < x1) {sx = 1;} 
    else sx = -1;
    if (y0 < y1) {sy = 1;} 
    else sy = -1;

    int err = dx - dy;

    while (1){
        pixel->x = x0;
        pixel->y = y0;
        SDL_FillRect(superf, pixel, 0xFFFFFF);

        if ((x0 == x1) && (y0 == y1)){
            break;
        }

        int e2 = 2 * err;
        if (e2 > -dy){
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx){
            err += dx;
            y0 += sy;
        }
    }

}

TPunto2D convertir2D(TPunto3D punto, int width, int height)    {
    TPunto2D nuevo;

    float fov = 10.0f;
    // Proyección simple en perspectiva
    float x_p = punto.x + fov / (punto.z + fov);  
    float y_p = punto.y + fov / (punto.z + fov);

    nuevo.x = (x_p + width/2);
    nuevo.y = (-y_p + height/2);

    return nuevo;
}



int main (int argc, char* argv[]){

    TPunto3D vertices3D[8] =    {{100,100,100},
                                {100,100,-100},
                                {-100,100,-100},
                                {-100,100,100},
                                {-100,-100,100},
                                {-100,-100,-100},
                                {100,-100,-100},
                                {100,-100,100}};
    TPunto2D vertices[8];

    int width = 900;
    int height = 600;

    SDL_Window* ventana = SDL_CreateWindow("Mi ventana",SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
    SDL_Surface* superf = SDL_GetWindowSurface(ventana);

    int app_running = 1;
    float anguloX = 0;

    while(app_running){
        SDL_Event event;
        
        anguloX = PI/64;
        for(int i=0; i<8; i++){
            rotar(&vertices3D[i],anguloX);
            printf("ROTADO -> %f %f %f\n", vertices3D[i].x, vertices3D[i].y, vertices3D[i].z);
            vertices[i] = convertir2D(vertices3D[i], width, height);
            printf("EN 2D -> %f %f\n\n", vertices[i].x, vertices[i].y);
        }

        SDL_FillRect(superf,&(SDL_Rect){0,0,width,height}, 0x00000000);

        for(int i=0; i<8; i++){
            int sig = (i+1)%4;
            dibujarLinea(vertices[i], vertices[sig], superf);
        }

        SDL_UpdateWindowSurface(ventana);

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                app_running = 0;
            }
        }
        SDL_Delay(100);
    }
}
