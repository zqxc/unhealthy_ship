#include "ship.h"
#include <math.h>

Ship create_ship(vec2 pos, vec2 vel) {
    Ship ship;
    ship.pos = pos;
    ship.vel = vel;
    ship.angle = 0.f;
    ship.dead = false;
    ship.last_shoot = 0;
    
    ship.ship_vertices[0] = (vec2) {0.f, -22.f};
    ship.ship_vertices[1] = (vec2) {-10.f, 10.f},
    ship.ship_vertices[2] = (vec2) {10.f, 10.f};
    return ship;
}

void rotate_ship_left(Ship* ship, float dt) {
    ship->angle -= (float) SHIP_ROTATION_SPEED * dt;
}

void rotate_ship_right(Ship* ship, float dt) {
    ship->angle += (float) SHIP_ROTATION_SPEED * dt;
}

void accelerate_ship(Ship* ship, float dt) {
    ship->vel.x += sinf(ship->angle) * (float) SHIP_ACCELERATION * dt;
    ship->vel.y -= cosf(ship->angle) * (float) SHIP_ACCELERATION * dt;
}
