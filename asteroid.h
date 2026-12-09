#ifndef ASTEROID_H_
#define ASTEROID_H_

#include "vector.h"
#include <stdbool.h>

#define ASTEROID_BASE_RADIUS 128
#define ASTEROID_ROTATION_SPEED 0.8
#define ASTEROID_VERTICES 20
#define ASTEROID_MIN_RADIUS (ASTEROID_BASE_RADIUS) / 4

typedef struct {
    vec2 vertices[ASTEROID_VERTICES];
    vec2 pos;
    vec2 vel;
    float angle;
    int radius;
    bool dead;
} Asteroid;

typedef struct AsteroidList AsteroidList;
typedef struct AsteroidList {
    Asteroid asteroid;
    AsteroidList* next;
    int length;
} AsteroidList;

Asteroid create_asteroid(vec2 pos, vec2 vel);
void rotate_asteroid(Asteroid* asteroid, float dt);
void random_asteroid_vertices(Asteroid* asteroid);
vec2 random_asteroid_position(void);
vec2 random_asteroid_velocity(void);

AsteroidList* create_asteroid_list(Asteroid asteroid);
AsteroidList* add_asteroid(AsteroidList* asteroid_list, Asteroid asteroid);
AsteroidList* destroy_asteroids(AsteroidList* asteroid_list);
void free_asteroid_list(AsteroidList* asteroid_list);

#endif  /* ASTEROID_H_ */
