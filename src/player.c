#include "player.h"

#include <stdio.h>
#include <stdlib.h>

Player_t *player_create(Island_t *island, unsigned int size)
{
    Player_t *player = (Player_t *)malloc(sizeof(Player_t));
    if (!player) return NULL;

    int rnd_pos_found = 0;
    while (!rnd_pos_found) {
        int rnd_value = GetRandomValue(0, island->number_tiles);

        if (island->tiles[rnd_value].is_walkable) {
            player->position = island->tiles[rnd_value].position;
            rnd_pos_found = 1;
        }
    }

    player->current_path = (PlayerPath_t *)malloc(sizeof(PlayerPath_t));
    if (!player->current_path) return NULL;

    player->current_path->path = NULL;
    player->is_moving = FALSE;
    player->current_path->length = 0;
    player->current_timer = PLAYER_MOVE_TIME_MSEC;

    player->size = size;

    return player;
}

void player_update(Player_t *player)
{
    PlayerPath_t *path = player->current_path;
    if (player->is_moving && path->path != NULL && path->length > 0) {
        if (player->current_timer > 0) {
            player->current_timer--;
        } else {
            path->length--;
            player->position = path->path[path->length];
            player->current_timer = PLAYER_MOVE_TIME_MSEC;

            if (path->length == 0) {
                player->is_moving = FALSE;
                path->length = 0;
            }
        }
    }
}

void player_render(Player_t *player)
{
    DrawRectangle(player->position.x * player->size,
                  player->position.y * player->size, player->size, player->size,
                  (Color){255, 230, 200, 255});
}

void player_input(Player_t *player, Island_t *island, Vector2 mouse_pos)
{
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vec2_t mouse_corrected = {(int)mouse_pos.x / player->size,
                                  (int)mouse_pos.y / player->size};

        if (is_walkable(island, mouse_corrected)) {
            size_t path_length = 0;
            Vec2_t *new_path = astar_find_path(island->finder, island->walkable,
                                               player->position,
                                               mouse_corrected, &path_length);
            if (new_path != NULL && path_length > 0) {
                /* Free any previous path before replacing it */
                free(player->current_path->path);
                player->current_path->path = new_path;
                player->current_path->length = path_length;
                player->current_timer = PLAYER_MOVE_TIME_MSEC;
                player->is_moving = TRUE;
            } else {
                free(new_path);
            }
        }
    }
}

void player_destroy(Player_t *player)
{
    if (!player) return;

    if (player->current_path) {
        free(player->current_path->path);
        free(player->current_path);
    }
    free(player);
}
