#ifndef ASTAR_NODE_H
#define ASTAR_NODE_H

#include "shared.h"

typedef struct AStarNode {
    Vector2 position;
    int f;
    int g;
    int h;
    int is_on_closed_list;
    int is_on_open_list;
    int is_walkable;
    struct AStarNode_t *parent_node;
} AStarNode_t;

AStarNode_t *create_node(Vector2 position, int is_walkable);

void set_g(AStarNode_t *node, int value);
void set_h(AStarNode_t *node, int value);
void set_fgh_to_zero(AStarNode_t *node);

#endif /* ASTAR_NODE_H */
