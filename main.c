#include <stdio.h>

#include "game.h"

int main(void) {
    srand(time(NULL));
    Game* game = init_game();
    if (game == NULL) {
        return 0;
    }
    
    while (!game->quit) {
        compute_delta(game);
        handle_events(game);
        update_objects(game);        
        clear(game);
        render(game);
    }

    destroy_game(game);
    return 0;
}
