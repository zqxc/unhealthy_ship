#ifndef BULLET_H_
#define BULLET_H_

#include <stdbool.h>

#include "vector.h"

#define BULLET_ACCELERATION 450

typedef struct {
    vec2 pos;
    vec2 vel;
    bool dead;
} Bullet;

typedef struct Bullets Bullets;
typedef struct Bullets {
    Bullet bullet;
    Bullets* next;
} Bullets;

Bullet create_bullet(vec2 pos, vec2 vel);
Bullets* create_bullets(Bullet bullet);
Bullets* add_bullet(Bullets* bullets, Bullet bullet);
Bullets* destroy_bullets(Bullets* bullets);
void free_bullets(Bullets* bullets);

#endif  /* BULLET_H_ */
