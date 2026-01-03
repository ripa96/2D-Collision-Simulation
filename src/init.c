#include "init.h"

Ball ball[BALL_COUNT];
Mouse mouse;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv){

    AppState* state = SDL_malloc(sizeof(AppState));
    *appstate = state;

    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Error initializing SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    srand(time(0));  

    float x_padding = 10;
    float y_padding = 10;

    for (int i = 0; i < BALL_COUNT; i++){
        // float radius = rand() % 10 + 1;
        float radius = 5;
        float randomness = rand() % 1 + 5;

        if(x_padding + (2 * radius) < GAME_WIDTH) {
            ball[i].x = radius + x_padding;
            x_padding += MAX_RADIUS + randomness;
        }
        else {
            x_padding = 0;
            y_padding += MAX_RADIUS + 5;
            ball[i].x = radius + x_padding + randomness;
        }
        ball[i].y = 100 + MAX_RADIUS + y_padding + (randomness * 2);
        ball[i].vx = 0;
        ball[i].vy = 0; 
        ball[i].radius = radius;
        ball[i].mass = radius;
        ball[i].mass_inv = 1.0f / radius;
    };
    

    state->window = SDL_CreateWindow(
        "Ball Physique",
        GAME_WIDTH,
        GAME_HEIGHT,
        0
    );

    if(!state->window){
        SDL_Log("Error creating window: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    state->renderer = SDL_CreateRenderer(state->window, NULL);

    if(!state->renderer){
        SDL_Log("Error creating renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    state->accumulator = 0;
    state->current_tick = SDL_GetTicks();
    state->last_tick = state->current_tick;

    InitSpatialGrid();

    return SDL_APP_CONTINUE;
}

