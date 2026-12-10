#include "island_generator.h"

#include <stdio.h>
#include <stdlib.h> /* malloc(), NULL, free() */

#include "shared.h"

#define MAX_GRASS_TILES 512
#define MAX_STONES 5
#define MAX_TREES 10

static void island_generate(Island_t *island);

Island_t *island_create(uint seed, uint width, uint height, uint tile_size)
{
    /* allocate memory for the island */
    Island_t *island = (Island_t *)malloc(sizeof(Island_t));
    if (!island) return NULL;

    /* allocate memory for the island tiles */
    island->tile_size = tile_size;
    island->width = width / tile_size;
    island->height = height / tile_size;
    island->number_tiles = island->width * island->height;
    island->tiles = (Tile_t *)malloc(sizeof(Tile_t) * island->number_tiles);
    if (!island->tiles) return NULL;

    island->walkable = (int *)malloc(sizeof(int) * island->number_tiles);
    if (island->walkable == NULL) return NULL;

    /* set seed */
    island->seed = seed;
    SetRandomSeed(seed);

    /* generate island */
    island_generate(island);

    /* create grid for generated island */
    island->finder = astar_init(island->number_tiles, island->height,
                                island->width, 0, 1, 0, 0, MANHATTAN, 1);

    return island;
}

static void island_generate(Island_t *island)
{
    /* make all tiles first water */
    for (uint i = 0; i < island->number_tiles; i++) {
        island->tiles[i].color = TILE_COLOR_BLUE;
        island->tiles[i].position.x = i % island->width;
        island->tiles[i].position.y = i / island->width;
        island->tiles[i].is_walkable = FALSE;
        island->tiles[i].content = TILE_EMPTY;
    }

    /* start building the island */
    uint grass_tiles_counter = 0;
    uint grass_tiles[MAX_GRASS_TILES];

    /* set the first grass tile in the center */
    Vec2_t center = {island->width / 2, island->height / 2};
    get_tile(island, (Vec2_t){center.x, center.y})->color = TILE_COLOR_GREEN;
    grass_tiles[grass_tiles_counter] =
        get_tile_id(island->width, (Vec2_t){center.x, center.y});
    grass_tiles_counter++;

    /* create the island itself */
    while (grass_tiles_counter < MAX_GRASS_TILES) {
        unsigned int random_tile_id =
            grass_tiles[GetRandomValue(0, grass_tiles_counter - 1)];

        Tile_t *tile = &island->tiles[random_tile_id];

        uint x = tile->position.x;
        uint y = tile->position.y;

        uint direction = GetRandomValue(0, 3);

        Vec2_t new_position = {x, y};

        switch (direction) {
            case 0:  // up
                if (y == 0) continue;
                new_position.y--;
                break;

            case 1:  // right
                if (x + 1 >= island->width) continue;
                new_position.x++;
                break;

            case 2:  // down
                if (y + 1 >= island->height) continue;
                new_position.y++;
                break;

            case 3:  // left
                if (x == 0) continue;
                new_position.x--;
                break;
        }

        Tile_t *new_tile = get_tile(island, new_position);

        // Don't add an already-grass tile
        if (new_tile->color == TILE_COLOR_GREEN) continue;

        new_tile->color = TILE_COLOR_GREEN;
        new_tile->is_walkable = TRUE;
        grass_tiles[grass_tiles_counter] =
            get_tile_id(island->width, new_position);

        grass_tiles_counter++;
    }

    /* create sand surroundings */
    uint tile_ids[8] = {0};
    for (uint y = 0; y < island->height; y++) {
        for (uint x = 0; x < island->width; x++) {
            Vec2_t pos = (Vec2_t){x, y};
            if (is_walkable(island, pos)) {
                get_surroundings(island, pos, tile_ids);
                for (int i = 0; i < 8; i++) {
                    if (tile_ids[i] == 0) continue;
                    if (island->tiles[tile_ids[i]].color == TILE_COLOR_BLUE) {
                        get_tile(island, pos)->color = TILE_COLOR_YELLOW;
                    }
                }
            }
        }
    }

    /* add tile content randomly */
    int finished = 0;
    uint contents[TILE_COUNT - 1] = {
        5, /* stones */
        4  /* trees */
    };

    while (!finished) {
        /* get a random tile */
        uint random_position = GetRandomValue(0, island->number_tiles);
        Tile_t *tile = get_tile_with_id(island, random_position);

        if (tile->is_walkable && tile->content == TILE_EMPTY) {
            uint random_tile = GetRandomValue(1, TILE_COUNT - 1);
            if (contents[random_tile - 1] > 0) {
                tile->content = (ContentType)random_tile;
                tile->is_walkable = FALSE;
                contents[random_tile - 1]--;
            }
        }

        for (int u = 0; u < TILE_COUNT - 1; u++) {
            finished = 1;
            if (contents[u] > 0) {
                finished = 0;
                break;
            }
        }
    }

    for (uint i = 0; i < island->number_tiles; i++) {
        island->walkable[i] = island->tiles[i].is_walkable;
    }
}

/*
 * The rendering of our wonderful island happens right here.
 * What a wonderful world this could be!
 */
void island_render(Island_t *island)
{
    /* loop through "one dimensional" tiles pointer */
    for (uint i = 0; i < island->number_tiles; i++) {
        Tile_t *tile = get_tile_with_id(island, i);
        Color tile_color;
        switch (tile->color) {
            case TILE_COLOR_GREEN:
                tile_color = (Color){122, 191, 36, 255};
                break;
            case TILE_COLOR_YELLOW:
                tile_color = (Color){245, 206, 51, 255};
                break;
            case TILE_COLOR_BLUE:
                tile_color = (Color){37, 150, 190, 255};
                break;
        }
        DrawRectangle(tile->position.x * island->tile_size,
                      tile->position.y * island->tile_size, island->tile_size,
                      island->tile_size, tile_color);

        Color content_color;
        switch (tile->content) {
            case TILE_EMPTY:
                content_color = (Color){0, 0, 0, 0};
                break;
            case TILE_STONE:
                content_color = (Color){40, 40, 40, 255};
                break;
            case TILE_TREE:
                content_color = (Color){255, 0, 0, 255};
                break;
            default:
                break;
        }

        DrawRectangle(tile->position.x * island->tile_size + 5,
                      tile->position.y * island->tile_size + 5,
                      island->tile_size - 10, island->tile_size - 10,
                      content_color);
    }
}

void island_destroy(Island_t *island)
{
    free(island->tiles);
    free(island->walkable);
    astar_free(island->finder);

    free(island);
}

/* tiles */
Tile_t *get_tile(Island_t *island, Vec2_t position)
{
    return &island->tiles[position.y * island->width + position.x];
}

/* get island tile with id */
Tile_t *get_tile_with_id(Island_t *island, uint id)
{
    return &island->tiles[id];
}

uint get_tile_id(uint island_width, Vec2_t position)
{
    return position.y * island_width + position.x;
}

bool_t is_walkable(Island_t *island, Vec2_t position)
{
    if (get_tile(island, position)->is_walkable) {
        return TRUE;
    }
    return FALSE;
}

uint is_on_map(Island_t *island, Vec2_t position)
{
    if (position.x < 0 || position.x > island->width || position.y < 0 ||
        position.y > island->height) {
        return 0;
    }
    return 1;
}

void get_surroundings(Island_t *island, Vec2_t position, uint tile_ids[8])
{
    int i = 0;
    for (int y = -1; y < 2; y++) {
        for (int x = -1; x < 2; x++) {
            Vec2_t pos = (Vec2_t){position.x + x, position.y + y};
            if (is_on_map(island, (Vec2_t){pos.x, pos.y})) {
                tile_ids[i] = get_tile_id(island->width, pos);
                i++;
            }
        }
    }
}
