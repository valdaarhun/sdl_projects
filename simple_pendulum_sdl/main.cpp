#include <math.h>
#include <stdio.h>
#include <stdbool.h>
#include <SDL3/SDL.h>

#define EPS 1e-9

#define HEIGHT 900
#define WIDTH 1600

#define grav_accel 9.8
#define TIME_STEP  1e-3

#define WHITE 0xffffffff
#define BLACK 0xff
#define RED   0xff0000ff

static inline double max(double a, double b) {
  if (a < b - EPS) return b;
  return a;
}

static inline double min(double a, double b) {
  if (a > b + EPS) return b;
  return a;
}

static inline void set_color(SDL_Renderer *renderer, int color) {
    SDL_SetRenderDrawColor(renderer, (color >> 24) & 0xff,
                           (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);
}

typedef struct {
    double x;
    double y;
} Position;

class Pendulum {
    double r;
    double l;
    double angle;
    double omega;
    double alpha;
    Position pos;

    void convert_polar_to_cartesian() {
        pos.x = (double)WIDTH / 2 + l * sin(angle);
        pos.y = l * cos(angle);
    }

public:
    Pendulum(double l) {
        this->l = l;
        r = 10;
        angle = M_PI / 26;
        convert_polar_to_cartesian();
        omega = 0.0;
        alpha = -1 * grav_accel * sin(angle);
    }

    Position get_position() {
        return pos;
    }

    void compute_position() {
        alpha = -1 * grav_accel * sin(angle) / l;
        omega += TIME_STEP * alpha;
        angle += TIME_STEP * omega + 0.5 * alpha * TIME_STEP * TIME_STEP;
        convert_polar_to_cartesian();
    }

    void fill_circle(SDL_Renderer *renderer) {
        double xs = max(pos.x - r, 0.0);
        double ys = max(pos.y - r, 0.0);
        double xe = min(pos.x + r, WIDTH);
        double ye = min(pos.y + r, HEIGHT);

        for (double j = ys; j < ye + EPS; j++) {
            for (double i = xs; i < xe + EPS; i++) {
                if ((i - pos.x) * (i - pos.x) + (j - pos.y) * (j - pos.y) < (r + EPS) * (r + EPS)) {
                    SDL_FRect pixel = {
                        .x = i, .y = j,
                        .w = 1, .h = 1,
                    };
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }
        }
    }
};

int main() {
    bool is_running = true;
    double t = 0;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "Failed to initialize SDL\n");
        return -1;
    }

    SDL_Window *window;
    SDL_Renderer *renderer;

    if (!(window = SDL_CreateWindow("Double Pendulum", WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE))) {
        fprintf(stderr, "Failed to create window\n");
        return -1;
    }

    if (!(renderer = SDL_CreateRenderer(window, NULL))) {
        fprintf(stderr, "Failed to get rendering context\n");
        return -1;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_ADD);

    SDL_Event event;
    Pendulum p = Pendulum(175);
    Pendulum p2 = Pendulum(700);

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

        // t += 0.1;
        p.compute_position();
        p2.compute_position();

        set_color(renderer, WHITE);

        Position pos = p.get_position();
        Position pos2 = p2.get_position();
        SDL_RenderLine(renderer, 800, 0, pos.x, pos.y);
        SDL_RenderLine(renderer, 800, 0, pos2.x, pos2.y);
        p.fill_circle(renderer);
        p2.fill_circle(renderer);

        // set_color(renderer, RED);
        // SDL_FRect center = {.x = circle.x - 1, .y = circle.y - 1, .w = 3, .h = 3};
        // SDL_RenderFillRect(renderer, &center);
        // SDL_RenderPoint(renderer, circle.x, circle.y);

        SDL_RenderPresent(renderer);
    }
}
