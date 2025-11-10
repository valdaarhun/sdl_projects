#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdio.h>
#include <math.h>
#include <SDL3/SDL.h>

#define HEIGHT 900
#define WIDTH 1600

#define WHITE 0xffffffff
#define BLACK 0xff

#define NPOINTS_PER_SIDE 100
#define NPOINTS (8 + 12 * NPOINTS_PER_SIDE)

static bool is_running;
double points[NPOINTS][3];

static inline void set_color(SDL_Renderer *renderer, int color) {
    SDL_SetRenderDrawColor(renderer, (color >> 24) & 0xff,
                           (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);
}

static void generate_cube() {
    double corners[][3] = {
        {150, 150, 150},
        {-150, 150, 150},
        {-150, -150, 150},
        {150, -150, 150},
        {150, 150, -150},
        {-150, 150, -150},
        {-150, -150, -150},
        {150, -150, -150},
    };
    int i = 8;

    std::copy(&corners[0][0], &corners[0][0] + 24, &points[0][0]);

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = 150;
        points[i][1] = -150;
        points[i++][2] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = -150;
        points[i][1] = -150;
        points[i++][2] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = -150;
        points[i][1] = 150;
        points[i++][2] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = 150;
        points[i][1] = 150;
        points[i++][2] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = 150;
        points[i][1] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
        points[i++][2] = 150;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = 150;
        points[i][1] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
        points[i++][2] = -150;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = -150;
        points[i][1] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
        points[i++][2] = 150;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = -150;
        points[i][1] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
        points[i++][2] = -150;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
        points[i][1] = 150;
        points[i++][2] = 150;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
        points[i][1] = -150;
        points[i++][2] = 150;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
        points[i][1] = 150;
        points[i++][2] = -150;
    }

    for(int j = 0; j < NPOINTS_PER_SIDE; j++) {
        points[i][0] = -150 + (j + 1) * 300.0 / NPOINTS_PER_SIDE;
        points[i][1] = -150;
        points[i++][2] = - 150;
    }
}

static void rotate_cube(double alpha, double beta, double gamma) {
    double a = cos(alpha), b = sin(alpha), c = cos(beta), d = sin(beta), e = cos(gamma), f = sin(gamma);
    // std::cout << "=======================\n";
    double x, y, z;
    for(int i = 0; i < NPOINTS; i++) {
        x = a*c*points[i][0] + points[i][1]*(a*d*f-b*e) + points[i][2]*(a*d*e+b*f);
        y = b*c*points[i][0] + points[i][1]*(b*d*f+a*e) + points[i][2]*(b*d*e-a*f);
        z = -d*points[i][0] + points[i][1]*(c*f) + points[i][2]*(c*e);
        points[i][0] = x;
        points[i][1] = y;
        points[i][2] = z;
        // std::cout << points[i][0] << ' ' << points[i][1] << ' ' << points[i][2] << std::endl;
    }
    // std::cout << "-----------------------\n";
}


static void render_cube(SDL_Renderer *renderer) {
    for(int i = 0; i < NPOINTS; i++) {
        double cx = points[i][0] + (double)WIDTH / 2;
        double cz = points[i][2] + (double)HEIGHT / 2;
        SDL_FRect rect = {
            .x = cx,
            .y = cz,
            .w = 5,
            .h = 5,
        };
        // std::cout << cx << ' ' << points[i][1] << ' ' << cz << std::endl;
        SDL_RenderFillRect(renderer, &rect);
    }
    // std::cout << "=======================\n";
}

int main() {
    is_running = true;
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Rotating Cube", WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_ADD);

    SDL_Event event;

    generate_cube();
    double gamma = 0.0002; // Rotation about X
    double beta = 0.0001; // Rotation about Y
    double alpha = 0.0003; // Rotation about Z

    while(is_running) {
        while(SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT
                || (event.type == SDL_EVENT_KEY_DOWN
                    && event.key.scancode == SDL_SCANCODE_Q))
            {
                is_running = false;
            }
        }

        set_color(renderer, BLACK);
        SDL_RenderClear(renderer);

        set_color(renderer, WHITE);

        rotate_cube(alpha, beta, gamma);
        render_cube(renderer);

        SDL_RenderPresent(renderer);
    }
}
