#include "textures.h"

#include <stdio.h> /* perror */
#include <stdlib.h>
#include <string.h>

const int MAX_TEXTURES = 20;

/* forward declarions */
static Texture2D get_texture(TextureMgr_t *tm, const char *name);

/* init the texture manager */
TextureMgr_t *tm_init(const char *assets_path)
{
    TextureMgr_t *tm = (TextureMgr_t *)malloc(sizeof(TextureMgr_t));
    if (tm == NULL) {
        perror("malloc() tm");
        exit(EXIT_FAILURE);
    }

    tm->textures =
        (TextureData_t *)malloc(sizeof(TextureData_t) * MAX_TEXTURES);
    if (tm->textures == NULL) {
        perror("malloc() tm->textures");
        exit(EXIT_FAILURE);
    }

    tm->assets_path = (char *)malloc(sizeof(char) * strlen(assets_path) + 1);

    if (tm->assets_path == NULL) {
        perror("malloc() tm->assets_path");
        exit(EXIT_FAILURE);
    }

    strcpy(tm->assets_path, assets_path);
    tm->textures_count = 0;

    return tm;
}

/* add a texture to the texture manager */
void tm_add(TextureMgr_t *tm, const char *name)
{
    /* create the path */
    size_t name_len, assets_path_len;
    name_len = strlen(name);
    assets_path_len = strlen(tm->assets_path);

    char *path;
    path = (char *)malloc(sizeof(char) * name_len * assets_path_len + 1);
    strcpy(path, tm->assets_path);
    strcat(path, name);

    /* check if we have space for a new texture */
    if (tm->textures_count < MAX_TEXTURES) {
        tm->textures[tm->textures_count].path = path;
        tm->textures[tm->textures_count].texture = LoadTexture(path);
        tm->textures_count++;
    } else {
        perror("no more capacity for textures");
        exit(EXIT_FAILURE);
    }
}

/* draw texture on screen: this function uses the
   internal function get_texture() to retrive the texture */
void draw_texture(TextureMgr_t *tm, const char *name, int x, int y, Color tint)
{
    DrawTexture(get_texture(tm, name), x, y, tint);
}

/* destroy the texture manager */
void tm_destroy(TextureMgr_t *tm)
{
    for (int i = 0; i < tm->textures_count; i++) {
        free(tm->textures[i].path);
    }

    free(tm->textures);
    free(tm->assets_path);
    free(tm);
}

static Texture2D get_texture(TextureMgr_t *tm, const char *name)
{
    for (int i = 0; i < tm->textures_count; i++) {
        if (strcmp(name, tm->textures[i].path) == 0) {
            return tm->textures[i].texture;
        }
    }
    return (Texture2D){};
}
