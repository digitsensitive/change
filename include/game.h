#ifndef GAME_H
#define GAME_H

/* includes */
#include "../include/raylib.h"
#include "camera.h"
#include "island_generator.h"
#include "player.h"
#include "textures.h"
#include "weather.h"

typedef enum { SCENE_MENU, SCENE_GAMEPLAY, SCENE_GAME_OVER } SceneType;

typedef struct Debug {
    bool_t is_enabled;
    int running_time;
} Debug_t;

typedef struct Game {
    unsigned int width;
    unsigned int height;
    unsigned int seed;
    char *title;
    SceneType scene;
    TextureMgr_t *tm;
    Island_t *island;
    Player_t *player;
    Weather_t *weather;
    Vector2 mouse_pos;
    Debug_t debug;
} Game_t;

Game_t *game_init(uint width, uint height, uint seed);
void game_loop(Game_t *game);
void game_update(Game_t *game);
void game_render(Game_t *game);
void game_destroy(Game_t *game);

#endif /* GAME_H */
