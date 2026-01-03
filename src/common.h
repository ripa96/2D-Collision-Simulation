#pragma once

#include <SDL3/SDL.h>
#include <stdlib.h>
#include <stdio.h>

#define GAME_WIDTH 1024
#define GAME_HEIGHT 768

typedef struct AppState {
    SDL_Window* window;
    SDL_Renderer* renderer;
    float last_tick;
    float current_tick;
    float delta_time;
    float accumulator;
} AppState;
