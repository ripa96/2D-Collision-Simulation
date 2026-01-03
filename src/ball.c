#include "ball.h"
#include "ball2.h"
#include "flags.h"

bool w_is_pressed = false;
bool s_is_pressed = false;
bool a_is_pressed = false;
bool d_is_pressed = false;

bool up_is_pressed = false;
bool down_is_pressed = false;
bool left_is_pressed = false;
bool right_is_pressed = false;

bool cursor_is_pressed = false;


void MoveBallsKeyboard(void *appstate){
    AppState *state = appstate;

    if (w_is_pressed){
        for(int i = 0; i < BALL_COUNT; i++){
            ball[i].y -= 800 * state->delta_time * BALL_SPEED;
        }
    }

    if (s_is_pressed){
        for(int i = 0; i < BALL_COUNT; i++){
            ball[i].y += 800 * state->delta_time * BALL_SPEED;
        }
    }
    
    if (a_is_pressed){
        for(int i = 0; i < BALL_COUNT; i++){
            ball[i].x -= 800 * state->delta_time * BALL_SPEED;
        }
    }
    if (d_is_pressed){
        for(int i = 0; i < BALL_COUNT; i++){
            ball[i].x += 800 * state->delta_time * BALL_SPEED;
        }
    }

    if(up_is_pressed){
        for(int i = 0; i < BALL_COUNT; i++){
            ball[i].vy -= SIMULATION_SPEED * (MANUAL_ACCELERATION_SPEED / ball[i].mass - SDL_STANDARD_GRAVITY) * state->delta_time;
        }
    }

    if(down_is_pressed){
        for(int i = 0; i < BALL_COUNT; i++){
            ball[i].vy += SIMULATION_SPEED * (MANUAL_ACCELERATION_SPEED / ball[i].mass + SDL_STANDARD_GRAVITY) * state->delta_time;
        }
    }

    if(left_is_pressed){
        for(int i = 0; i < BALL_COUNT; i++){
            ball[i].vx -= SIMULATION_SPEED * MANUAL_ACCELERATION_SPEED / ball[i].mass * state->delta_time;
        }
    }

    if(right_is_pressed){
        for(int i = 0; i < BALL_COUNT; i++){
            ball[i].vx += SIMULATION_SPEED * MANUAL_ACCELERATION_SPEED / ball[i].mass * state->delta_time;
        }
    }

    if(cursor_is_pressed){
        
        float distance_x;
        float distance_y;
        float distance_squared;
        float distance_total;
        float distance_x_multiplier;
        float distance_y_multiplier;

        for(int i = 0; i < BALL_COUNT; i++){
            distance_x = (mouse.x - ball[i].x);
            distance_y = (mouse.y - ball[i].y);

            distance_squared = (distance_x*distance_x) + (distance_y*distance_y);

            if (distance_squared < 10.0f) distance_squared = 10.0f;

            distance_total = SDL_sqrt(distance_squared);

            distance_x_multiplier = (distance_x / distance_total); 
            distance_y_multiplier = (distance_y / distance_total);
        
            ball[i].vx += SIMULATION_SPEED * MANUAL_ACCELERATION_SPEED  * distance_x_multiplier / ball[i].mass * state->delta_time;
            ball[i].vy += (SIMULATION_SPEED * MANUAL_ACCELERATION_SPEED * distance_y_multiplier / ball[i].mass + SDL_STANDARD_GRAVITY) * state->delta_time;
        }
    }

}



void Step(void *appstate){
    AppState *state = appstate;

    for(int i = 0; i < BALL_COUNT; i++){

        if(!a_is_pressed && !d_is_pressed){
            ball[i].x += SIMULATION_SPEED * ball[i].vx * state->delta_time * BALL_SPEED;
        }
        else
        {
            ball[i].vx = 0;
        }

        if(!w_is_pressed && !s_is_pressed){
            ball[i].y += SIMULATION_SPEED * ball[i].vy * state->delta_time * BALL_SPEED;
        }
        else{
            ball[i].vy = 0;
        }

        if(!up_is_pressed && !down_is_pressed && !cursor_is_pressed){
            ball[i].vy += SIMULATION_SPEED * SDL_STANDARD_GRAVITY * state->delta_time;
        }
    }
}




