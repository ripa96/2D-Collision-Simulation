

#define STIFFNES 0.5f
#define SLOP 0.01f
#define ITERATIONS 5


#include "ball.h"
#include "ball2.h"
#include <string.h>

#define CELL_SIZE (MAX_RADIUS * 2 + 4)
#define GRID_WIDTH (GAME_WIDTH / CELL_SIZE + 1)
#define GRID_HEIGHT (GAME_HEIGHT / CELL_SIZE + 1)

typedef struct BallNode {
    int ball_index;
    struct BallNode* next;
} BallNode;

static BallNode* grid[GRID_WIDTH * GRID_HEIGHT]; 
static BallNode node_pool[BALL_COUNT * 2];        
static int node_pool_index = 0;

void InitSpatialGrid() {
    memset(grid, 0, sizeof(grid));
}

void ClearSpatialGrid() {
    memset(grid, 0, sizeof(grid));
    node_pool_index = 0; // Reset pool usage
}

BallNode* AllocNode(int index) {
    BallNode* node = &node_pool[node_pool_index++];
    node->ball_index = index;
    node->next = NULL;
    return node;
}

void InsertBallsIntoGrid() {
    for (int i = 0; i < BALL_COUNT; i++) {
        int cell_x = (int)(ball[i].x / CELL_SIZE);
        int cell_y = (int)(ball[i].y / CELL_SIZE);

        if (cell_x < 0 || cell_x >= GRID_WIDTH || cell_y < 0 || cell_y >= GRID_HEIGHT)
            continue;

        int cell_index = cell_y * GRID_WIDTH + cell_x;
        BallNode* node = AllocNode(i);
        node->next = grid[cell_index];
        grid[cell_index] = node;
    }
}

void ResolveCollision(int i, int j) {
    Ball* A = &ball[i];
    Ball* B = &ball[j];

    float dx = B->x - A->x;
    float dy = B->y - A->y;
    float dist2 = dx*dx + dy*dy;
    float r = A->radius + B->radius;

    if (dist2 >= r*r) return; // No collision
    float distance = SDL_sqrtf(dist2);
    if (distance == 0.0f) distance = 0.01f; // Prevent divide-by-zero

    float nx = dx / distance;
    float ny = dy / distance;

    float overlap = r - distance;

    float slop = SLOP;
    float percent = STIFFNES;
    float correction = SDL_max(overlap - slop, 0.0f) / (A->mass + B->mass) * percent;

    A->x -= correction * B->mass * nx;
    A->y -= correction * B->mass * ny;
    B->x += correction * A->mass * nx;
    B->y += correction * A->mass * ny;

    float rvx = B->vx - A->vx;
    float rvy = B->vy - A->vy;
    float velAlongNormal = rvx * nx + rvy * ny;

    if (velAlongNormal > 0) return;

    float e = BALL_DAMPENING_Y;

    float k = -(1 + e) * velAlongNormal;
    k /= A->mass_inv + B->mass_inv;

    float impulseX = k * nx;
    float impulseY = k * ny;

    A->vx -= impulseX * A->mass_inv;
    A->vy -= impulseY * A->mass_inv;
    B->vx += impulseX * B->mass_inv;
    B->vy += impulseY * B->mass_inv;
}

void HandleCollisions() {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            int base_index = y * GRID_WIDTH + x;
            BallNode* a = grid[base_index];
            while (a) {
                // Only look at self and forward cells to avoid duplicate checking
                for (int dy = 0; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx < 0 || ny < 0 || nx >= GRID_WIDTH || ny >= GRID_HEIGHT) continue;
                        if (dy == 0 && dx <= 0) continue; // Skip current and left neighbors

                        int neighbor_index = ny * GRID_WIDTH + nx;
                        BallNode* b = grid[neighbor_index];
                        while (b) {
                            int i = a->ball_index;
                            int j = b->ball_index;
                            ResolveCollision(i, j);
                            b = b->next;
                        }
                    }
                }
                // Also check within the same cell
                BallNode* b = a->next;
                while (b) {
                    int i = a->ball_index;
                    int j = b->ball_index;
                    ResolveCollision(i, j);
                    b = b->next;
                }
                a = a->next;
            }
        }
    }
}

void Collisions() {
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {
        ClearSpatialGrid();
        InsertBallsIntoGrid();
        HandleCollisions();
    }
}


void Collision_Walls() {
    for (int i = 0; i < BALL_COUNT; i++) {
        if (ball[i].y + ball[i].radius > GAME_HEIGHT) {
            if (abs(ball[i].vy) < 10) {
                ball[i].y = GAME_HEIGHT - ball[i].radius;
                ball[i].vy = 0;
                ball[i].vx *= BALL_DAMPENING_X;
            } else {
                ball[i].y -= 2 * (ball[i].y + ball[i].radius - GAME_HEIGHT);
                ball[i].vy = -ball[i].vy * BALL_DAMPENING_Y;
                ball[i].vx *= BALL_DAMPENING_X;
            }
        } else if (ball[i].y - ball[i].radius < 0) {
            ball[i].y = 2 * ball[i].radius - ball[i].y + 1;
            ball[i].vy = -ball[i].vy * BALL_DAMPENING_Y;
            ball[i].vx *= BALL_DAMPENING_X;
        }

        if (ball[i].x - ball[i].radius < 0) {
            ball[i].x = 2 * ball[i].radius - ball[i].x;
            ball[i].vx = -ball[i].vx * BALL_DAMPENING_X;
        } else if (ball[i].x + ball[i].radius > GAME_WIDTH) {
            ball[i].x -= 2 * (ball[i].x + ball[i].radius - GAME_WIDTH);
            ball[i].vx = -ball[i].vx * BALL_DAMPENING_X;
        }
    }
}

