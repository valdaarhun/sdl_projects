#include <math.h>
#include <stdio.h>
#include <stdbool.h>

#include <SDL3/SDL.h>

#define HEIGHT 900
#define WIDTH  1600
#define STEP 5
#define THICKNESS 5
#define STEP_2 1
#define THICKNESS_2 1

#define WHITE  0xffffffff
#define YELLOW 0xf3d858f0

#define EPS 1e-9

static bool is_running;

typedef struct {
  double x;
  double y;
  double r;
  double angle;
} Circle;

static Circle light_source;
static Circle obstacle;

static SDL_FRect walls[9];

static inline double max(double a, double b) {
  if (a < b - EPS) return b;
  return a;
}

static inline double min(double a, double b) {
  if (a > b + EPS) return b;
  return a;
}

static void fill_circle(SDL_Renderer *renderer, Circle *c, int color) {
  double xs = max(c->x - c->r, 0.0f);
  double xe = min(c->x + c->r, WIDTH);
  double ys = max(c->y - c->r, 0.0f);
  double ye = min(c->y + c->r, HEIGHT);
  double x = c->x;
  double y = c->y;
  double r = c->r;

  SDL_SetRenderDrawColor(renderer, (color >> 24) & 0xff,
                         (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);

  for(double i = ys; i < ye + EPS; i += 1.0f) {
    for(double j = xs; j < xe + EPS; j += 1.0f) {
      if ((j - x) * (j - x) + (i - y) * (i - y) < (r + EPS) * (r + EPS)) {
        SDL_FRect pixel = {
          .x = j,
          .y = i,
          .w = 1,
          .h = 1,
        };
        SDL_RenderFillRect(renderer, &pixel);
      }
    }
  }
}

static bool check_collision(int x, int y) {
  for(int i = 0; i < 9; i++) {
    int xs = walls[i].x;
    int ys = walls[i].y;
    int w = walls[i].w;
    int h = walls[i].h;
    if (x >= xs && x <= xs + w && y >= ys && y <= ys + h)
      return true;
  }

  if (x >= obstacle.x - obstacle.r && x <= obstacle.x + obstacle.r
      && y >= obstacle.y - obstacle.r && y <= obstacle.y + obstacle.r
  ) {
    return ((y - obstacle.y) * (y - obstacle.y) + (x - obstacle.x) * (x - obstacle.x)) <= obstacle.r * obstacle.r;
  }

  return !(x >= 0 && x <= WIDTH && y >= 0 && y <= HEIGHT);
}

static void extend_rays_from_circle(SDL_Renderer *renderer, Circle *circle, int color) {
  SDL_SetRenderDrawColor(renderer, (color >> 24) & 0xff,
                         (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);

  for(double angle = circle->angle - M_PI / 6; angle < circle->angle + M_PI / 6 + EPS; angle += M_PI / 360) { 
    SDL_FRect rect = {
      .x = circle->x,
      .y = circle->y,
      .w = THICKNESS,
      .h = THICKNESS,
    };

    while(!check_collision(rect.x, rect.y)) {
      SDL_RenderFillRect(renderer, &rect);
      rect.x += STEP * cos(angle);
      rect.y -= STEP * sin(angle);
    }
  }
}

static void set_environment(SDL_Renderer *renderer) {
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_ADD);
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
  SDL_RenderClear(renderer);

  fill_circle(renderer, &obstacle, 0);

  walls[0] = {.x = 0, .y = 0, .w = 300, .h = 300};
  walls[1] = {.x = 300, .y = 0, .w = 300, .h = 100};
  walls[2] = {.x = 1000, .y = 0, .w = 300, .h = 100};
  walls[3] = {.x = 1300, .y = 0, .w = 300, .h = 300};
  walls[4] = {.x = 0, .y = 600, .w = 300, .h = 300};
  walls[5] = {.x = 300, .y = 800, .w = 300, .h = 100};
  walls[6] = {.x = 1000, .y = 800, .w = 300, .h = 100};
  walls[7] = {.x = 1300, .y = 600, .w = 300, .h = 300};
  walls[8] = {.x = 600, .y = 200, .w = 400, .h = 500};

  for(int i = 0; i < 9; i++) {
    SDL_RenderFillRect(renderer, &walls[i]);
  }
}

int main() {
  is_running = true;

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    fprintf(stderr, "Failed to initialize SDL\n");
    return -1;
  }

  SDL_Window *window;
  if (!(window = SDL_CreateWindow("Ray Tracing in SDL3", WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE))) {
    fprintf(stderr, "Failed to create window\n");
    return -1;
  }

  SDL_Renderer *renderer;

  if (!(renderer = SDL_CreateRenderer(window, NULL))) {
    fprintf(stderr, "Failed to get rendering context\n");
    return -1;
  }

  light_source.x = 400;
  light_source.y = 250;
  light_source.r = 1;
  light_source.angle = 0;

  obstacle.x = 500;
  obstacle.y = 450;
  obstacle.r = 60;
  obstacle.angle = 0;

  SDL_Event event;

  while(is_running) {
    set_environment(renderer);

    while(SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        is_running = false;
      } else if (event.type == SDL_EVENT_MOUSE_MOTION && event.motion.state != 0) {
        light_source.x = event.motion.x;
        light_source.y = event.motion.y;
      } else if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.scancode == SDL_SCANCODE_DOWN)
          light_source.y = min(light_source.y + STEP, HEIGHT - light_source.r);
        else if (event.key.scancode == SDL_SCANCODE_UP)
          light_source.y = max(light_source.y - STEP, light_source.r);
        else if (event.key.scancode == SDL_SCANCODE_LEFT)
          light_source.x = max(light_source.x - STEP, light_source.r);
        else if (event.key.scancode == SDL_SCANCODE_RIGHT)
          light_source.x = min(light_source.x + STEP, WIDTH - light_source.r);
        else if (event.key.scancode == SDL_SCANCODE_A)
          light_source.angle += M_PI / 120;
        else if (event.key.scancode == SDL_SCANCODE_D)
          light_source.angle -= M_PI / 120;
      }
    }

    fill_circle(renderer, &light_source, WHITE);
    extend_rays_from_circle(renderer, &light_source, YELLOW);

    SDL_RenderPresent(renderer);
  }

  SDL_DestroyWindow(window);

  return 0;
}
