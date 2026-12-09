#include "game.h"

Game* init_game() {
    Game* game = malloc(sizeof(Game));
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return NULL;
    }

    game->window = SDL_CreateWindow(
        "Asteroids",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN);
    if (game->window == NULL) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        return NULL;
    }

    game->renderer = SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (game->renderer == NULL) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        return NULL;
    }

    game->ship = init_ship();

    game->bullets = NULL;
    
    game->asteroids = create_asteroid_list(init_asteroid());
    game->asteroids = add_asteroid(game->asteroids, init_asteroid());
    game->asteroids = add_asteroid(game->asteroids, init_asteroid());

    game->quit = false;

    game->level = 1;
    
    game->dt = 0.f;
    game->curr_time = 0.f;
    game->prev_time = 0.f;

    return game;
}

void destroy_game(Game *game) {
    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);
    
    free_bullets(game->bullets);
    free_asteroid_list(game->asteroids);
    free(game);
    
    SDL_Quit();
}

Ship init_ship() {
    Ship ship = create_ship(center_vec(), (vec2){0.f, 0.f});
    return ship;
}

vec2 center_vec(void) {
    vec2 v;
    v.x = SCREEN_WIDTH / 2.f;
    v.y = SCREEN_HEIGHT / 2.f;
    return v;
}

void compute_delta(Game* game) {
    game->curr_time = (float) SDL_GetTicks();
    game->dt = (game->curr_time - game->prev_time) / 1000.f;
    game->prev_time = game->curr_time;
}

void handle_input(Game* game) {
    const Uint8* keyboard = SDL_GetKeyboardState(NULL);
    
    if (keyboard[SDL_SCANCODE_ESCAPE]) {
        game->quit = true;
        return;
    }

    if (keyboard[SDL_SCANCODE_LEFT]) {
        rotate_ship_left(&game->ship, game->dt);
    }

    if (keyboard[SDL_SCANCODE_RIGHT]) {
        rotate_ship_right(&game->ship, game->dt);
    }

    if (keyboard[SDL_SCANCODE_UP]) {
        accelerate_ship(&game->ship, game->dt);
    }

    if (keyboard[SDL_SCANCODE_SPACE]) {
        if (SDL_GetTicks() - game->ship.last_shoot <= SHOOT_DELAY) {
            return;
        }
        
        game->ship.last_shoot = SDL_GetTicks();
        
        vec2 a = (vec2){game->ship.pos.x, game->ship.pos.y};
        vec2 b = (vec2){BULLET_ACCELERATION * sinf(game->ship.angle),
                        -BULLET_ACCELERATION * cosf(game->ship.angle)};
        Bullet bullet = create_bullet(a, b);
        game->bullets = add_bullet(game->bullets, bullet);
    }
}

void handle_events(Game *game) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_QUIT: 
            game->quit = true;
            break;
            
        default:
            break;
        }
    }
    
    handle_input(game);
}

void clear(Game* game) {
    SDL_SetRenderDrawColor(game->renderer, 255, 255, 255, 255);
    SDL_RenderClear(game->renderer);
}

void draw_verices(SDL_Renderer* renderer, vec2 pos, const vec2* object_vert, float angle, int radius, int size_vertices) {
    vec2 vertices[size_vertices];
    for (int i = 0; i < size_vertices; ++i) {
        vertices[i] = rotate(object_vert[i], angle);
        vertices[i] = scale(vertices[i], (float)radius);
        vertices[i] = add(vertices[i], pos);
    }

    for (int i = 0; i < size_vertices; ++i) {
        SDL_RenderDrawLineF(renderer,
                            vertices[i].x, vertices[i].y,
                            vertices[(i+1)%size_vertices].x, vertices[(i+1)%size_vertices].y);
    }
}

void draw_asteroid_list(SDL_Renderer* renderer, AsteroidList* asteroid_list) {
    while (asteroid_list != NULL) {
        draw_verices(renderer, asteroid_list->asteroid.pos, asteroid_list->asteroid.vertices, asteroid_list->asteroid.angle, asteroid_list->asteroid.radius, ASTEROID_VERTICES);
        asteroid_list = asteroid_list->next;
    }
}

void draw_bullets(SDL_Renderer* renderer, Bullets* bullets) {
    while (bullets != NULL) {
        draw_bullet(renderer, bullets->bullet);
        bullets = bullets->next;
    }
}

void draw_bullet(SDL_Renderer* renderer, Bullet bullet) {
    SDL_Rect t;
    t.h = 6;
    t.w = 6;
    t.x = bullet.pos.x;
    t.y = bullet.pos.y;
    SDL_RenderDrawRect(renderer, &t);
}

void render(Game* game) {
    SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
    
    draw_verices(game->renderer, game->ship.pos, game->ship.ship_vertices, game->ship.angle, 1, SHIP_VERTICES);
    draw_asteroid_list(game->renderer, game->asteroids);
    draw_bullets(game->renderer, game->bullets);
    
    SDL_RenderPresent(game->renderer);
}

static void bound_pos(vec2* pos) {
    if (pos->x < 0) {
        pos->x += (float) SCREEN_WIDTH;
    }
    if (pos->x >= SCREEN_WIDTH) {
        pos->x -= (float) SCREEN_WIDTH;
    }
    if (pos->y < 0.f) {
        pos->y += (float) SCREEN_HEIGHT;
    }
    if (pos->y >= SCREEN_HEIGHT) {
        pos->y -= (float) SCREEN_HEIGHT;
    }
}

void update_ship(Ship* ship, float dt) {
    ship->pos = add(ship->pos, scale(ship->vel, dt));
    bound_pos(&ship->pos);
}

AsteroidList* update_asteroid_list(Game *game) {
    AsteroidList* t = game->asteroids;
    while (t != NULL) {
        if (!t->asteroid.dead) {
            update_asteroid(&t->asteroid, game->dt);
        }
        t = t->next;
    }
    
    return game->asteroids;
}

void update_asteroid(Asteroid *asteroid, float dt) {
    asteroid->pos = add(asteroid->pos,
                             scale(asteroid->vel, dt));
    bound_pos(&asteroid->pos);
    rotate_asteroid(asteroid, dt);
}

Bullets* update_bullets(Bullets* bullets, float dt) {
    Bullets* t = bullets;
    while (t != NULL) {
        float x = t->bullet.pos.x;
        float y = t->bullet.pos.y;
        
        if (x > SCREEN_WIDTH || x < 0 || y > SCREEN_HEIGHT || y < 0 ) {
            t->bullet.dead = true;
        }

        if (!t->bullet.dead) {
            update_bullet(&(t->bullet), dt);
        }
        t = t->next;
    }
    
    return bullets;
}

void update_bullet(Bullet* bullet, float dt) {
    bullet->pos = add(bullet->pos,
                      scale(bullet->vel,  dt));
}

void update_objects(Game *game) {
    update_ship(&game->ship, game->dt);
    if (check_asteroid_list_collision(game->ship.pos, game->asteroids)) {
        game->quit = true;
        return;
    }

    game->asteroids = update_asteroid_list(game);
    game->bullets = update_bullets(game->bullets, game->dt);
    check_bullets_collision(game);
    
    Bullets* new_bullets = destroy_bullets(game->bullets);
    free_bullets(game->bullets);
    game->bullets = new_bullets;

    AsteroidList* new_asteroids = destroy_asteroids(game->asteroids);
    free_asteroid_list(game->asteroids);
    game->asteroids = new_asteroids;
    if (new_asteroids == NULL) {
        new_game(game);
    }
}

void check_bullets_collision(Game* game) {
    Bullets* b = game->bullets;
    while (b != NULL) {
        AsteroidList* a = game->asteroids;
        while (a != NULL) {
            if (check_collision(b->bullet.pos,
                                a->asteroid.pos,
                                a->asteroid.radius) && !b->bullet.dead && !a->asteroid.dead) {
                b->bullet.dead = true;
                a->asteroid.dead = true;
            }
            a = a->next;
        }
        b = b->next;
    }
}

bool check_asteroid_list_collision(vec2 ship_pos, AsteroidList* asteroid_list) {
    while (asteroid_list != NULL) {
        /* if (check_collision(ship_pos, asteroid_list->asteroid.pos, asteroid_list->asteroid.radius)) { */
        /*     return true; */
        /* } */
        if (check_collision(ship_pos,
                            asteroid_list->asteroid.pos,
                            asteroid_list->asteroid.radius)) {
            return true;
        }
        asteroid_list = asteroid_list->next;
    }
    return false;
}

Asteroid init_asteroid() {
    Asteroid asteroid = create_asteroid(random_asteroid_position(), random_asteroid_velocity());
    random_asteroid_vertices(&asteroid);
    return asteroid;
}

bool check_collision(vec2 a, vec2 b, int r) {
    float xd = a.x - b.x;
    float yd = a.y - b.y;
    float d = xd*xd + yd*yd;
    return d < r*r;
}

void new_game(Game* game) {
    game->level += 1;
    
    game->ship.pos = center_vec();
    game->ship.vel = (vec2){0.f, 0.};
    
    game->asteroids = create_asteroid_list(init_asteroid());
    for (int i = 0; i < game->level+1; ++i) {
        game->asteroids = add_asteroid(game->asteroids, init_asteroid());
        game->asteroids = add_asteroid(game->asteroids, init_asteroid());
    }
}
