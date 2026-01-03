#pragma once

#define BALL_COUNT 2000

#define BALL_DAMPENING_X 0.85f
#define BALL_DAMPENING_Y 0.7f
#define BALL_SPEED 1
#define SIMULATION_SPEED 12
#define MANUAL_ACCELERATION_SPEED 300.0f

#define MAX_RADIUS 10
#define MIN_RADIUS 1

typedef struct {
    float x, y;
    float radius;
    float vx, vy;
    float mass;
    float mass_inv; 
} Ball;

extern Ball ball[BALL_COUNT];

void MoveBallsKeyboard(void *appstate);
void Step(void *appstate);
void Collisions();
void Collision_Walls();
void Collision_Balls();
void RenderCircle(void *appstate);