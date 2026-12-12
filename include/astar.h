#ifndef ASTAR_H
#define ASTAR_H

#include <stddef.h> /* size_t */
#include <stdint.h> /* uint8_t */

#include "shared.h"

typedef enum { MANHATTAN, EUCLIDEAN, CHEBYSHEV, OCTILE } HeuristicFunction;

typedef struct AStarNode {
    struct AStarNode_t *parent_node;
    Vec2_t position;
    int f;
    int g;
    int h;
    bool_t is_on_closed_list;
    bool_t is_on_open_list;
    bool_t is_walkable;
} AStarNode_t;

typedef struct AStarNodeList {
    AStarNode_t **items;
    size_t count;
    size_t capacity;
} AStarNodeList_t;

typedef struct AStarGrid {
    AStarNode_t *nodes;
    int size;
    int width;
    int height;
} AStarGrid_t;

typedef struct AStarFinder {
    AStarGrid_t *grid;
    AStarNodeList_t *closed_list;
    AStarNodeList_t *open_list;
    HeuristicFunction heuristic;
    bool_t include_start_node;
    bool_t include_end_node;
    bool_t diagonal_allowed;
    bool_t allow_path_as_close_as_possible;
    float weight;
} AStarFinder_t;

/* astar */
AStarFinder_t *astar_init(int size, int height, int width,
                          bool_t include_start_node, bool_t include_end_node,
                          bool_t diagonal_allowed,
                          bool_t allow_path_as_close_as_possible,
                          HeuristicFunction heuristic, int weight);

Vec2_t *astar_find_path(AStarFinder_t *finder, const int *walkable,
                        const Vec2_t start, const Vec2_t end,
                        size_t *path_length);
void astar_free(AStarFinder_t *finder);

/* node */
void astar_node_init(AStarNode_t *node, Vec2_t position);
void set_g(AStarNode_t *node, int value);
void set_h(AStarNode_t *node, int value);
void set_parent(AStarNode_t *node, AStarNode_t *parent);
void set_fgh_to_zero(AStarNode_t *node);

/* utilites */
int astar_calculate_heuristic(HeuristicFunction heuristic_function, Vec2_t pos0,
                              Vec2_t pos1, int weight);
Vec2_t *backtrace(AStarNode_t *end_node, bool_t include_start_node,
                  bool_t include_end_node, size_t *path_length);

#endif /* ASTAR */
