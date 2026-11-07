#include "node.h"

#include <stdio.h>  /* perror() */
#include <stdlib.h> /* malloc(), NULL, exit(), EXIT_FAILURE */

/* forward declarations */
static void calculate_f(AStarNode_t *node);

/* non-static functions */
AStarNode_t *create_node(Vector2 position, int is_walkable)
{
    AStarNode_t *node = (AStarNode_t *)malloc(sizeof(AStarNode_t));

    if (node == NULL) {
        perror("ERROR: Malloc of AStarNode_t failed");
        exit(EXIT_FAILURE);
    }

    node->position = position;
    node->f = 0;
    node->g = 0;
    node->h = 0;
    node->is_on_closed_list = 0;
    node->is_on_open_list = 0;
    node->is_walkable = is_walkable;
    node->parent_node = NULL;

    return node;
}

void set_g(AStarNode_t *node, int value)
{
    node->g = value;
    calculate_f(node);
}

void set_h(AStarNode_t *node, int value)
{
    node->h = value;
    calculate_f(node);
}

void set_fgh_to_zero(AStarNode_t *node) { node->f = node->g = node->h = 0; }

/* static functions */
static void calculate_f(AStarNode_t *node) { node->f = node->g + node->h; }
