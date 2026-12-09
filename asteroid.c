#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "asteroid.h"
#include "game.h"

Asteroid create_asteroid(vec2 pos, vec2 vel) {
    Asteroid asteroid;
    asteroid.pos = pos;
    asteroid.vel = vel;
    asteroid.radius = ASTEROID_BASE_RADIUS;
    asteroid.angle = 0;
    asteroid.dead = false;
    return asteroid;
}

void rotate_asteroid(Asteroid *asteroid, float dt) {
    asteroid->angle += (float) ASTEROID_ROTATION_SPEED * dt;
}

void random_asteroid_vertices(Asteroid* asteroid) {
    for (int i = 0; i < ASTEROID_VERTICES; ++i) {
        float r = (float) rand() / (float) RAND_MAX * 0.3f + 0.7f;
        float angle = (float)i / (float) ASTEROID_VERTICES * M_PI * 2.f;
        asteroid->vertices[i].x = r * sinf(angle);
        asteroid->vertices[i].y = r * cosf(angle);
    }
}

vec2 random_asteroid_position() {
    vec2 v;
    while (true) {
        v = (vec2) {rand() % SCREEN_WIDTH, rand() % SCREEN_HEIGHT};
        if (!check_collision(center_vec(), v, ASTEROID_BASE_RADIUS + 100)) {
            return v;
        }
    }
}

vec2 random_asteroid_velocity() {
    vec2 v;
    v.x = (50.f + (rand() % 50)) * (((rand() % 100) <= 50) ? 1 : -1) ;
    v.y = (50.f + (rand() % 50)) * (((rand() % 100) <= 50) ? 1 : -1) ;
    return v;
}

AsteroidList* create_asteroid_list(Asteroid asteroid) {
    AsteroidList* asteroid_list = malloc(sizeof(AsteroidList));
    asteroid_list->asteroid = asteroid;
    asteroid_list->next = NULL;
    asteroid_list->length = 1;
    return asteroid_list;
}

AsteroidList* add_asteroid(AsteroidList* asteroid_list, Asteroid asteroid) {
    AsteroidList* tmp = asteroid_list;
    if (tmp == NULL) {
        return create_asteroid_list(asteroid);
    }
    
    while (tmp->next != NULL) {
        tmp = tmp->next;
    }
    
    tmp->next = create_asteroid_list(asteroid);
    asteroid_list->length += 1;
    return asteroid_list;
}

void free_asteroid_list(AsteroidList *asteroid_list) {
    if (asteroid_list == NULL) {
        return;
    }

    free_asteroid_list(asteroid_list->next);
    free(asteroid_list);
}

AsteroidList* destroy_asteroids(AsteroidList* asteroid_list) {
    AsteroidList* new_asteroids = NULL;
    AsteroidList* ast = asteroid_list;
    while (ast != NULL) {
        if (!ast->asteroid.dead) {
            new_asteroids = add_asteroid(new_asteroids, ast->asteroid);
        } else if (ast->asteroid.radius > ASTEROID_MIN_RADIUS){
            Asteroid a = create_asteroid(add(ast->asteroid.pos, (vec2){8.f, 8.f}), scale(random_asteroid_velocity(), 1.5f));
            Asteroid b = create_asteroid(add(ast->asteroid.pos, (vec2){-8.f, -8.f}), scale(random_asteroid_velocity(), 1.5f));
            
            if ((a.vel.x > 0 && b.vel.x > 0) ||
                (a.vel.x < 0 && b.vel.x < 0)) {
                b.vel.x *= -1;
            }
            if ((a.vel.y > 0 && b.vel.y > 0) ||
                (a.vel.y < 0 && b.vel.y < 0)) {
                b.vel.y *= -1;
            }
            
            a.radius = ast->asteroid.radius / 2;
            b.radius = ast->asteroid.radius / 2;
    
            random_asteroid_vertices(&a);
            random_asteroid_vertices(&b);

            new_asteroids = add_asteroid(new_asteroids, a);
            new_asteroids = add_asteroid(new_asteroids, b);
        }
        ast = ast->next;
    }
    return new_asteroids;
}
