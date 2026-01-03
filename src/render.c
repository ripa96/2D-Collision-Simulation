#include "common.h"
#include "ball.h" // no includes in this header

#define SEGMENTS 10
#define VERTICES_PER_CIRCLE (SEGMENTS * 3)
#define PADDING 0

void RenderCircle(void *appstate){
    AppState *state = appstate;

    static SDL_Vertex vertices[VERTICES_PER_CIRCLE]; // Reuse this buffer
    static float sin_table[SEGMENTS + 1];
    static float cos_table[SEGMENTS + 1];
    static int tables_initialized = 0;

    if (!tables_initialized) {
        float angle_step = 2.0f * SDL_PI_F / SEGMENTS;
        for (int j = 0; j <= SEGMENTS; j++) {
            float angle = j * angle_step;
            sin_table[j] = SDL_sinf(angle);
            cos_table[j] = SDL_cosf(angle);
        }
        tables_initialized = 1;
    }


    for (int i = 0; i < BALL_COUNT; i++) {
        float x = ball[i].x;
        float y = ball[i].y;
        float r = ball[i].radius + PADDING;
        float v = SDL_sqrt(ball[i].vx*ball[i].vx + ball[i].vy*ball[i].vy);
        float red = v / 80;
        // float green = 0.1f;
        float green = v / 80;
        // float blue = 80 / v;
        float blue = 1;


        if(v < 1) blue = 1;

        SDL_FColor color = {red, green, blue, 1.0f};

        for (int j = 0; j < SEGMENTS; j++) {
            SDL_FPoint center = { x, y };
            SDL_FPoint point1 = {
                x + cos_table[j] * r,
                y + sin_table[j] * r
            };
            SDL_FPoint point2 = {
                x + cos_table[j + 1] * r,
                y + sin_table[j + 1] * r
            };

            vertices[j * 3 + 0].position = center;
            vertices[j * 3 + 0].color = color;

            vertices[j * 3 + 1].position = point1;
            vertices[j * 3 + 1].color = color;

            vertices[j * 3 + 2].position = point2;
            vertices[j * 3 + 2].color = color;
        }

        int result = SDL_RenderGeometry(state->renderer, NULL, vertices, VERTICES_PER_CIRCLE, NULL, 0);
        if (result < 0) {
            SDL_Log("SDL_RenderGeometry failed: %s", SDL_GetError());
        }
    }
}

// --------------- "GLOW" VERSION

// void RenderCircle(void *appstate){
//     AppState *state = appstate;

//     static SDL_Vertex vertices[VERTICES_PER_CIRCLE]; // Reuse this buffer
//     static float sin_table[SEGMENTS + 1];
//     static float cos_table[SEGMENTS + 1];
//     static int tables_initialized = 0;

//     if (!tables_initialized) {
//         float angle_step = 2.0f * SDL_PI_F / SEGMENTS;
//         for (int j = 0; j <= SEGMENTS; j++) {
//             float angle = j * angle_step;
//             sin_table[j] = SDL_sinf(angle);
//             cos_table[j] = SDL_cosf(angle);
//         }
//         tables_initialized = 1;
//     }


//     for (int i = 0; i < BALL_COUNT; i++) {
//         float x = ball[i].x;
//         float y = ball[i].y;
//         float r = ball[i].radius;
//         // --- Compute speed & color as before ---
//         float speed = SDL_sqrtf(ball[i].vx * ball[i].vx + ball[i].vy * ball[i].vy);
//         float t = speed / 80.0f;
//         if (t > 1.0f) t = 1.0f;

//         SDL_FColor color;
//         if (t < 0.5f) {
//             float k = t / 0.5f;
//             color.r = 0.0f;
//             color.g = k;
//             color.b = 1.0f - k;
//         } else {
//             float k = (t - 0.5f) / 0.5f;
//             color.r = k;
//             color.g = 1.0f - k;
//             color.b = 0.0f;
//         }
//         color.a = 1.0f;

//         // --- Render GLOW ---
//         SDL_FColor glow_color = color;
//         glow_color.a = 0.2f + 0.3f * t; // More glow when faster

//         float glow_radius = r + 10.0f + 5.0f * t; // Bigger glow at higher speed

//         for (int j = 0; j < SEGMENTS; j++) {
//             SDL_FPoint center = { x, y };
//             SDL_FPoint point1 = {
//                 x + cos_table[j] * glow_radius,
//                 y + sin_table[j] * glow_radius
//             };
//             SDL_FPoint point2 = {
//                 x + cos_table[j + 1] * glow_radius,
//                 y + sin_table[j + 1] * glow_radius
//             };

//             vertices[j * 3 + 0].position = center;
//             vertices[j * 3 + 0].color = glow_color;

//             vertices[j * 3 + 1].position = point1;
//             vertices[j * 3 + 1].color = glow_color;

//             vertices[j * 3 + 2].position = point2;
//             vertices[j * 3 + 2].color = glow_color;
//         }

//         SDL_RenderGeometry(state->renderer, NULL, vertices, VERTICES_PER_CIRCLE, NULL, 0);

//         }
//     }
