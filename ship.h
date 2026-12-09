#ifndef SHIP_H_
#define SHIP_H_

#include "vector.h"
#include <stdbool.h>

#define SHIP_ACCELERATION 150
#define SHIP_ROTATION_SPEED 6
#define SHIP_VERTICES 3
#define SHOOT_DELAY 250

typedef struct {
    vec2 pos;
    vec2 vel;
    vec2 ship_vertices[3];
    float angle;
    int last_shoot;
    bool dead;
} Ship;

Ship create_ship(vec2 pos, vec2 vel);
void rotate_ship_left(Ship* ship, float dt);
void rotate_ship_right(Ship* ship, float dt);
void accelerate_ship(Ship* ship, float dt);

#endif /* SHIP_H_ */
