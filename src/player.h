#ifndef PLAYER_H
#define PLAYER_H

#include "island_generator.h"
#include "shared.h"

#define PLAYER_MOVE_TIME_MSEC 10

typedef struct PlayerPath {
    Vec2_t *path;
    size_t length;
} PlayerPath_t;

typedef struct Player {
    Vec2_t position;
    PlayerPath_t *current_path;
    bool_t is_moving;
    int current_timer;
    unsigned int size;
} Player_t;

Player_t *player_create(Island_t *island, unsigned int size);
void player_update(Player_t *player);
void player_render(Player_t *player);
void player_input(Player_t *player, Island_t *island, Vector2 mouse_pos);
void player_destroy(Player_t *player);

#endif /* PLAYER_H */
