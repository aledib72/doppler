#include "raylib.h"
#include <math.h>

#define WIDTH 900
#define HEIGHT 600
#define A 340.29
#define MAX_WAVES 50

typedef struct {
    double x; 
    double U; 
} block_t;

typedef struct {
    double xfa;
    double xfi;
} wave_t;

// Auxiliary function to draw a single wave
void drawWave(wave_t *wave, int screen_y) {
    double center = (wave->xfa + wave->xfi) / 2.0;
    double radius = (wave->xfa - wave->xfi) / 2.0;

    if (radius > 0.0 && radius < 2000.0) {
        DrawCircleLines((int)center, screen_y, radius, BLACK);
    }
}

// Auxiliary function to update physics and draw all active waves
void updateAndDrawWaves(wave_t waves[], double dt, int screen_y) {
    for (int i = 0; i < MAX_WAVES; i++) {
        if (waves[i].xfa != 0.0 && waves[i].xfi != 0.0) {
            // Wave expands at the speed of sound
            waves[i].xfa += A * dt;
            waves[i].xfi -= A * dt;

            drawWave(&waves[i], screen_y);
        }
    }
}

// Auxiliary function to emit a new wave from the block's position
void emitWave(wave_t waves[], int *index, block_t *b) {
    waves[*index].xfa = b->x;
    waves[*index].xfi = b->x;
    
    (*index)++;
    if (*index >= MAX_WAVES) *index = 0; // Ring buffer logic
}

// Auxiliary function to render the entire system
void drawSystem(block_t *b, wave_t waves[], double dt, int screen_y) {
    DrawLine(0, screen_y, WIDTH, screen_y, BLACK);
    
    DrawRectangle((int)b->x - 20, screen_y - 15, 40, 30, RED);
    
    updateAndDrawWaves(waves, dt, screen_y);
}

int main(void) {
    InitWindow(WIDTH, HEIGHT, "Doppler Effect");
    SetTargetFPS(60);

    block_t block;
    block.U = 50.0;
    block.x = WIDTH / 2.0;

    wave_t waves[MAX_WAVES] = {0};
    int wave_index = 0;

    double timer = 0.0;
    double emission_frequency = 0.8;

    while (!WindowShouldClose()) {
        double dt = (double)GetFrameTime(); 

        // Block physics
        block.x += block.U * dt;
        if (block.x > WIDTH + 50.0) block.x = -50.0;

        // Wave emission logic
        timer += dt;
        if (timer >= emission_frequency) {
            timer = 0.0;
            emitWave(waves, &wave_index, &block);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        int pos_y = HEIGHT / 2;
        drawSystem(&block, waves, dt, pos_y);

        DrawText(TextFormat("Car Velocity (U): %.1f", block.U), 10, 10, 20, DARKGRAY);

        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}