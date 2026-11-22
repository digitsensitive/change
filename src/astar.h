#ifndef ASTAR_H
#define ASTAR_H

#include <stddef.h> /* size_t */
#include <stdint.h> /* uint8_t */

#include "shared.h"

typedef enum { MANHATTAN, EUCLIDEAN, CHEBYSHEV, OCTILE } HeuristicFunction;

typedef struct AStarNode {
    struct AStarNode_t *parent_node; /* 8 bytes */
    Vec2_t position;                 /* 8 bytes */
    int f;                           /* 4 bytes */
    int g;                           /* 4 bytes */
    int h;                           /* 4 bytes */
    int is_on_closed_list;           /* 4 bytes */
    int is_on_open_list;             /* 4 bytes */
    int is_walkable;                 /* 4 bytes */
} AStarNode_t;

typedef struct AStarNodeList {
    AStarNode_t **items;
    size_t count;
    size_t capacity;
} AStarNodeList_t;

typedef struct AStarGrid {
    AStarNode_t *nodes; /* 8 bytes */
    int size;           /* 4 bytes */
    int width;          /* 4 bytes */
    int height;         /* 4 bytes */
} AStarGrid_t;

typedef struct AStarFinder {
    AStarGrid_t *grid;                   /* 8 bytes */
    AStarNodeList_t *closed_list;        /* 8 bytes */
    AStarNodeList_t *open_list;          /* 8 bytes */
    HeuristicFunction heuristic;         /* 4 bytes */
    int include_start_node;              /* 4 bytes */
    int include_end_node;                /* 4 bytes */
    int diagonal_allowed;                /* 4 bytes */
    int allow_path_as_close_as_possible; /* 4 bytes */
    float weight;                        /* 4 bytes */
} AStarFinder_t;

/* --- astar --- */
AStarFinder_t *astar_init(int size, int height, int width,
                          int include_start_node, int include_end_node,
                          int diagonal_allowed,
                          int allow_path_as_close_as_possible,
                          HeuristicFunction heuristic, int weight);

Vec2_t *astar_find_path(AStarFinder_t *finder,
                        const int *walkable, /* 8 bytes */
                        const Vec2_t start, const Vec2_t end,
                        size_t *path_length);
void astar_free(AStarFinder_t *finder);

/* --- grid --- */
/* void astar_grid_reset(AStarGrid_t *grid); */

/* --- node --- */
void astar_node_init(AStarNode_t *node, Vec2_t position);
void set_g(AStarNode_t *node, int value);
void set_h(AStarNode_t *node, int value);
void set_parent(AStarNode_t *node, AStarNode_t *parent);
void set_fgh_to_zero(AStarNode_t *node);
/* void astar_node_reset(AStarNode_t *node); */
/* void calculate_f(AStarNode_t *node); */
/* AStarNode_t *node_get_at(AStarGrid_t *grid, Vec2_t position); */

/* --- utilites --- */
int astar_calculate_heuristic(HeuristicFunction heuristic_function, Vec2_t pos0,
                              Vec2_t pos1, int weight);
Vec2_t *backtrace(AStarNode_t *end_node, int include_start_node,
                  int include_end_node, size_t *path_length);

#endif /* ASTAR */
