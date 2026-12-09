#include <stdlib.h>
#include "bullet.h"

Bullet create_bullet(vec2 pos, vec2 vel) {
    Bullet bullet;
    bullet.pos = pos;
    bullet.vel = vel;
    bullet.dead = false;
    return bullet;
}

Bullets* create_bullets(Bullet bullet) {
    Bullets* bullets = malloc(sizeof(Bullets));
    bullets->bullet = bullet;
    bullets->next = NULL;
    return bullets;
}

Bullets* add_bullet(Bullets* bullets, Bullet bullet) {
    if (bullets == NULL) {
        return create_bullets(bullet);
    }

    Bullets* tmp = bullets;
    while (tmp->next != NULL) {
        tmp = tmp->next;
    }
    
    tmp->next = create_bullets(bullet);
    return bullets;
}

void free_bullets(Bullets* bullets) {
    if (bullets == NULL) {
        return;
    }

    free_bullets(bullets->next);
    free(bullets);
}

Bullets* destroy_bullets(Bullets* bullets) {
    Bullets* new_bullets = NULL;
    Bullets* t = bullets;
    while (t != NULL) {
        if (!t->bullet.dead) {
            new_bullets = add_bullet(new_bullets, t->bullet);
        }
        t = t->next;
    }
    return new_bullets;
}
