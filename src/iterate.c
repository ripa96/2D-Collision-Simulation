#include "common.h"
#include "ball.h" // no includes in this header

#define TARGET_FPS 100
#define TARGET_FRAME_TIME 1000 / TARGET_FPS
#define FIXED_TIMESTEP (1.0f / 200.0f)  // updates per second
#define MAX_FRAME_TIME 0.05f 


SDL_AppResult SDL_AppIterate(void *appstate){
    AppState *state = appstate;

    SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, SDL_ALPHA_OPAQUE); 
    SDL_RenderClear(state->renderer);
    SDL_SetRenderDrawColor(state->renderer, 255, 255, 255, SDL_ALPHA_OPAQUE); 

    // Measure frame time
    state->last_tick = state->current_tick;
    state->current_tick = SDL_GetTicks();
    float frame_time = (state->current_tick - state->last_tick) / 1000.0f;

    if (frame_time > MAX_FRAME_TIME) frame_time = MAX_FRAME_TIME;

    state->accumulator += frame_time;

    while (state->accumulator >= FIXED_TIMESTEP) {
        state->delta_time = FIXED_TIMESTEP; // always fixed

        MoveBallsKeyboard(appstate);
        Step(appstate);
        Collisions();
        Collision_Walls();

        state->accumulator -= FIXED_TIMESTEP;
    }

   
    RenderCircle(appstate);

    // Delay to control max framerate 
    Uint64 frame_elapsed = SDL_GetTicks() - state->current_tick;
    if(frame_elapsed < TARGET_FRAME_TIME) SDL_Delay(TARGET_FRAME_TIME - frame_elapsed);

    SDL_RenderPresent(state->renderer);

    return SDL_APP_CONTINUE;
}
