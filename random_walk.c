#include<SDL2/SDL.h>
#include <SDL2/SDL_video.h>
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define WIDTH 800
#define HEIGHT 600
#define SCALE 10

typedef struct Velocity{
    int vx,vy;

} Velocity;

typedef struct {
    float r,g,b;
}RGB;

typedef struct{
    int x,y;
    Uint32 color;
}walker;

Velocity get_random(){
    int choice=rand()%4;
    if(choice==0){
        return (Velocity){1,0};//right
    }
    else if(choice==1){
        return (Velocity){-1,0};//left
    }
    else if(choice==2){
        return (Velocity){0,1};//down
    }
    else{
        return (Velocity){0,-1};//up
    }

    fprintf(stderr,"choice=%d\n",choice);
    exit(-1);
}



void move_walker(walker* w,SDL_Surface* surface){
             Velocity v=get_random();
    for(int i=0;i<SCALE;i++){
        w->x+=v.vx;
        w->y+=v.vy;
        if (w->x < 0) w->x = WIDTH;
        if (w->x > WIDTH) w->x = 0;
        if (w->y < 0) w->y = HEIGHT;
        if (w->y > HEIGHT) w->y = 0;
        SDL_Rect rect=(SDL_Rect){w->x,w->y,2,2};
        SDL_FillRect(surface,&rect,w->color);
           }


}

float hue2rgb(float p, float q, float t) {

  if (t < 0)
    t += 1;
  if (t > 1)
    t -= 1;
  if (t < 1./6)
    return p + (q - p) * 6 * t;
  if (t < 1./2)
    return q;
  if (t < 2./3)
    return p + (q - p) * (2./3 - t) * 6;

  return p;

}
RGB hsl2rgb(float h,float s, float l){
    RGB result;
    if(0==s){
        result.r=result.g=result.b=l*255;
    }
    else{
        float q=l<0.5?l*(1+s):l+s-l*s;
        float p=2*l-q;
        result.r=hue2rgb(p,q,h+1./3)*255;
        result.g=hue2rgb(p,q,h)*255;
        result.b=hue2rgb(p,q,h-1./3)*255;
    }
    return result;

}

void create_agents(walker* agents,int num_agents,SDL_Surface* surface){
    for(int i=0;i<num_agents;i++){
        agents[i].x=WIDTH/2;
        agents[i].y=HEIGHT/2;
        RGB rgb=hsl2rgb(rand()%360/360.0f,1,0.5);
        Uint32 color=SDL_MapRGB(surface->format,rgb.r,rgb.g,rgb.b);
        agents[i].color=color;
        }
}

int main(int argc, char* argv[]){

       int num_agents=5;
    if(argc==1){
        num_agents=5;
    }
    else if(argc==2){
        num_agents=atoi(argv[1]);
    }
    else{
        printf("Usage: %s <num_agents>\n",argv[0]);
        return -1;
    }
     srand(time(NULL));

    SDL_Window* window=SDL_CreateWindow("walker", SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WIDTH,HEIGHT,0);

    SDL_Renderer* renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);

    SDL_Surface* surface=SDL_GetWindowSurface(window);
    SDL_Rect rect=(SDL_Rect){WIDTH/2,HEIGHT/2,2,2};

    walker* agents=calloc(num_agents,sizeof(walker));
    create_agents(agents,num_agents,surface);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_Event e;
    int app_running=1;
    while(app_running){
        while(SDL_PollEvent(&e)){
            if(e.type==SDL_QUIT){
                app_running=0;
                break;
            }
        }

        for(int i =0;i<num_agents;i++){

        move_walker(&agents[i],surface);
        }
        SDL_UpdateWindowSurface(window);
               SDL_Delay(30);
    }
}
