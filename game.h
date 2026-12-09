#ifndef GAME_H_
#define GAME_H_

#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include <SDL2/SDL.h>

#include "vector.h"
#include "ship.h"
#include "asteroid.h"
#include "bullet.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
    AsteroidList* asteroids;
    Bullets* bullets;
    Ship ship;
    float curr_time;
    float prev_time;
    float dt;
    bool quit;
    int level;
} Game;

void handle_input(Game* game);

Ship init_ship(void);
void update_ship(Ship* ship, float dt);

Asteroid init_asteroid(void);
void draw_asteroid_list(SDL_Renderer* renderer, AsteroidList *asteroid_list);
bool check_asteroid_list_collision(vec2 ship_pos, AsteroidList* asteroid_list);
AsteroidList* update_asteroid_list(Game* game);
void update_asteroid(Asteroid* asteroid, float dt);

Bullets* update_bullets(Bullets* bullets, float dt);
void update_bullet(Bullet* bullet, float dt);
void draw_bullets(SDL_Renderer* renderer, Bullets* bullets);
void draw_bullet(SDL_Renderer* renderer, Bullet bullet);
void check_bullets_collision(Game* game);
Bullets* remove_dead_bullets(Bullets* bullets);

Game* init_game(void);
void clear(Game* game);
void render(Game* game);
void destroy_game(Game* game);

void update_objects(Game* game);

void handle_events(Game* game);
void compute_delta(Game* game);
vec2 center_vec(void);

bool check_collision(vec2 a, vec2 b, int r);

void draw_verices(SDL_Renderer* renderer, vec2 pos, const vec2* object_vert, float angle, int radius, int size_vertices);

void new_game(Game* game);

#endif /* GAME_H_ */
