#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <time.h>

typedef struct{
    int x,y,velikost,rotation;
}Snowflake;

int main(){
    srand(time(NULL));
    Snowflake snowflakes[1000];
    int snowCount =0;
    int running =1;

    SDL_Window* window = SDL_CreateWindow("Hello UPR!", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 750, 750, SDL_WINDOW_SHOWN);   
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_Texture* snowTexture = IMG_LoadTexture(renderer, "snowflake.svg");
    SDL_Event event;

    while(running){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                running = 0;
            }else if(event.type==SDL_MOUSEBUTTONDOWN &&snowCount<1000){
                int velikost =(rand()% 50)+30;
                snowflakes[snowCount++] =(Snowflake){event.motion.x-velikost/2,event.motion.y-velikost/2,velikost,0};
            }
        }
        SDL_RenderClear(renderer);
        for(int i=0;i<snowCount;i++){ //let it snow ^_^
            snowflakes[i].y++;
            snowflakes[i].rotation++;
            SDL_Rect snowRect ={snowflakes[i].x, snowflakes[i].y, snowflakes[i].velikost, snowflakes[i].velikost};
            SDL_RenderCopyEx(renderer, snowTexture, NULL, &snowRect, snowflakes[i].rotation, NULL, SDL_FLIP_NONE);
        }
        SDL_RenderPresent(renderer);
    }
    SDL_Quit();
    return 0;
}