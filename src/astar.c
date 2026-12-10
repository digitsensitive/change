#include "astar.h"

#include <math.h>      /* sqrt() */
#include <stdio.h>     /* perror() */
#include <stdlib.h>    /* malloc(), NULL, exit(), EXIT_FAILURE, abs() */
#include <sys/param.h> /* MIN(), MAX() */

/* --- forward declarations --- */
static void astar_node_reset(AStarNode_t *node, const bool_t walkable);
static int *astar_grid_surrounding_nodes(AStarGrid_t *grid, Vec2_t position,
                                         bool_t is_diagonal_allowed,
                                         size_t *count);
static void astar_grid_reset(AStarGrid_t *grid, const int *walkable);
static void calculate_f(AStarNode_t *node);
static AStarNode_t *node_get_at(AStarGrid_t *grid, Vec2_t position);
static AStarNode_t *node_get_by_id(AStarGrid_t *grid, int id);

static void astar_node_list_init(AStarNodeList_t *list);
static int astar_node_list_push(AStarNodeList_t *list, AStarNode_t *node);
static int astar_node_list_remove(AStarNodeList_t *list, AStarNode_t *node);
static AStarNode_t *astar_node_list_find_min_f(AStarNodeList_t *list);
static void astar_node_list_free(AStarNodeList_t *list);

/* --- non-static functions --- */
AStarFinder_t *astar_init(int size, int height, int width,
                          bool_t include_start_node, bool_t include_end_node,
                          bool_t diagonal_allowed,
                          bool_t allow_path_as_close_as_possible,
                          HeuristicFunction heuristic, int weight)
{
    AStarFinder_t *finder = (AStarFinder_t *)malloc(sizeof(AStarFinder_t));

    if (finder == NULL) {
        perror("malloc() finder");
        exit(EXIT_FAILURE);
    }

    finder->grid = (AStarGrid_t *)malloc(sizeof(AStarGrid_t));

    if (finder->grid == NULL) {
        perror("malloc() grid");
        exit(EXIT_FAILURE);
    }

    finder->grid->size = size;
    finder->grid->width = width;
    finder->grid->height = height;
    finder->grid->nodes = (AStarNode_t *)malloc(sizeof(AStarNode_t) * size);
    if (finder->grid->nodes == NULL) {
        perror("malloc() grid nodes");
        exit(EXIT_FAILURE);
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            AStarNode_t *node = &finder->grid->nodes[y * width + x];
            astar_node_init(node, (Vec2_t){x, y});
        }
    }

    finder->closed_list =
        (AStarNodeList_t *)malloc(sizeof(AStarNodeList_t) * size);

    if (finder->closed_list == NULL) {
        perror("malloc() closed list");
        exit(EXIT_FAILURE);
    }

    astar_node_list_init(finder->closed_list);

    finder->open_list =
        (AStarNodeList_t *)malloc(sizeof(AStarNodeList_t) * size);

    if (finder->open_list == NULL) {
        perror("malloc() open list");
        exit(EXIT_FAILURE);
    }

    astar_node_list_init(finder->open_list);

    finder->heuristic = heuristic;
    finder->include_start_node = include_start_node;
    finder->include_end_node = include_end_node;
    finder->diagonal_allowed = diagonal_allowed;
    finder->allow_path_as_close_as_possible = allow_path_as_close_as_possible;
    finder->weight = weight;

    return finder;
}

Vec2_t *astar_find_path(AStarFinder_t *finder, const int *walkable,
                        const Vec2_t start, const Vec2_t end,
                        size_t *path_length)
{
    /* reset lists */
    astar_node_list_free(finder->closed_list);
    astar_node_list_free(finder->open_list);

    /* reset grid */
    astar_grid_reset(finder->grid, walkable);

    /* get start and end node */
    AStarNode_t *start_node = node_get_at(finder->grid, start);
    AStarNode_t *end_node = node_get_at(finder->grid, end);

    /* Break if end position is not walkable */
    if (start_node == NULL || end_node == NULL || !end_node->is_walkable) {
        return NULL;
    }

    /* Push start node on open list */
    start_node->is_on_open_list = TRUE;
    astar_node_list_push(finder->open_list, start_node);

    /* Loop over grid, if not walkable set FGH to zero
     * if walkable, we set the H value.
     */
    for (int i = 0; i < finder->grid->size; i++) {
        AStarNode_t *node = node_get_by_id(finder->grid, i);

        if (!node->is_walkable) {
            /* not walkable, set FGH to zero */
            set_fgh_to_zero(node);
            node->is_on_closed_list = TRUE;
            astar_node_list_push(finder->closed_list, node);
        } else {
            /* walkable */
            set_h(node, astar_calculate_heuristic(
                            finder->heuristic, node->position,
                            end_node->position, finder->weight));
        }
    }

    /* As long open list not empty, continue searching path */
    while (finder->open_list->count > 0) {
        /* get node with lowest F value */
        AStarNode_t *current_node =
            astar_node_list_find_min_f(finder->open_list);

        /* move current node from open to closed list */
        current_node->is_on_open_list = FALSE;
        astar_node_list_remove(finder->open_list, current_node);
        current_node->is_on_closed_list = TRUE;
        astar_node_list_push(finder->closed_list, current_node);

        /* end reached */
        if (current_node == end_node) {
            return backtrace(end_node, finder->include_start_node,
                             finder->include_end_node, path_length);
        }

        size_t count = 0;
        int *surrounding_nodes =
            astar_grid_surrounding_nodes(finder->grid, current_node->position,
                                         finder->diagonal_allowed, &count);

        for (size_t i = 0; i < count; i++) {
            AStarNode_t *neightbor =
                node_get_by_id(finder->grid, surrounding_nodes[i]);

            if (neightbor->is_on_closed_list) {
                continue;
            }

            int is_diagonal =
                (neightbor->position.x != current_node->position.x) &&
                (neightbor->position.y != current_node->position.y);
            int step_cost =
                is_diagonal ? (int)(finder->weight * 1.41421f) : finder->weight;
            int next_g_value = current_node->g + step_cost;

            if (!neightbor->is_on_open_list || next_g_value < neightbor->g) {
                set_g(neightbor, next_g_value);
                set_parent(neightbor, current_node);

                if (!neightbor->is_on_open_list) {
                    neightbor->is_on_open_list = 1;
                    astar_node_list_push(finder->open_list, neightbor);
                }
            }
        }

        free(surrounding_nodes);
    }

    return NULL;
}

void astar_free(AStarFinder_t *finder)
{
    free(finder->grid->nodes);
    free(finder->grid);
    free(finder->closed_list);
    free(finder->open_list);
    free(finder);
}

void astar_node_init(AStarNode_t *node, Vec2_t position)
{
    node->position = position;
    node->f = 0;
    node->g = 0;
    node->h = 0;
    node->is_on_closed_list = FALSE;
    node->is_on_open_list = FALSE;
    node->is_walkable = FALSE;
    node->parent_node = NULL;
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

void set_parent(AStarNode_t *node, AStarNode_t *parent)
{
    node->parent_node = (struct AStarNode_t *)parent;
}

void set_fgh_to_zero(AStarNode_t *node) { node->f = node->g = node->h = 0; }

/* --- static functions --- */
static void astar_grid_reset(AStarGrid_t *grid, const int *walkable)
{
    for (int i = 0; i < grid->size; i++) {
        astar_node_reset(&grid->nodes[i], walkable[i]);
    }
}

static int *astar_grid_surrounding_nodes(AStarGrid_t *grid, Vec2_t position,
                                         bool_t is_diagonal_allowed,
                                         size_t *count)
{
    const uint x_min = position.x - 1;
    const uint x_max = position.x + 1;
    const uint y_min = position.y - 1;
    const uint y_max = position.y + 1;

    int temp[8] = {0};
    int node_count = 0;
    for (uint y = y_min; y <= y_max; y++) {
        for (uint x = x_min; x <= x_max; x++) {
            if (x < 0 || x >= grid->width || y < 0 || y >= grid->height) {
                continue;
            }

            if (x == position.x && y == position.y) {
                continue;
            }

            if (grid->nodes[y * grid->width + x].is_walkable) {
                if (is_diagonal_allowed || x == position.x || y == position.y) {
                    temp[node_count++] = y * grid->width + x;
                }
            }
        }
    }

    int *nodes = (int *)malloc(sizeof(int) * node_count);
    for (int i = 0; i < node_count; i++) {
        nodes[i] = temp[i];
    }

    *count = node_count;
    return nodes;
}

static void astar_node_reset(AStarNode_t *node, const bool_t walkable)
{
    node->parent_node = NULL;
    set_fgh_to_zero(node);
    node->is_on_closed_list = FALSE;
    node->is_on_open_list = FALSE;
    node->is_walkable = walkable;
}

static void calculate_f(AStarNode_t *node) { node->f = node->g + node->h; }

static AStarNode_t *node_get_at(AStarGrid_t *grid, Vec2_t position)
{
    if (position.x < 0 || position.x >= grid->width || position.y < 0 ||
        position.y >= grid->height) {
        return NULL;
    }

    return &grid->nodes[(position.y * grid->width + position.x)];
}

static AStarNode_t *node_get_by_id(AStarGrid_t *grid, int id)
{
    return &grid->nodes[id];
}

/* list */
static void astar_node_list_init(AStarNodeList_t *list)
{
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

/* push a new node to the list */
static int astar_node_list_push(AStarNodeList_t *list, AStarNode_t *node)
{
    if (node == NULL) return -1;

    /* check if list is full */
    if (list->count == list->capacity) {
        size_t new_capacity = (list->capacity == 0) ? 32 : list->capacity * 2;
        AStarNode_t **new_items = (AStarNode_t **)realloc(
            list->items, new_capacity * sizeof(AStarNode_t *));
        if (new_items == NULL) return -1;
        list->items = new_items;
        list->capacity = new_capacity;
    }

    list->items[list->count++] = node;
    return 1;
}

static int astar_node_list_remove(AStarNodeList_t *list, AStarNode_t *node)
{
    if (node == NULL) return -1;

    /* list->count = 5 */
    for (size_t i = 0; i < list->count; i++) {
        if (list->items[i] == node) {
            for (size_t j = i + 1; j < list->count; j++) {
                list->items[j - 1] = list->items[j];
            }
            list->count--;
            return 1;
        }
    }

    return -1;
}

/* find node with smallest f-value or NULL if list is empty */
static AStarNode_t *astar_node_list_find_min_f(AStarNodeList_t *list)
{
    if (list->count == 0) return NULL;

    AStarNode_t *winner = list->items[0];
    for (size_t i = 1; i < list->count; i++) {
        AStarNode_t *candidate = list->items[i];
        if (candidate->f < winner->f) {
            winner = candidate;
        }
    }

    return winner;
}

static void astar_node_list_free(AStarNodeList_t *list)
{
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

/* ================ UTILITIES ================ */
int astar_calculate_heuristic(HeuristicFunction heuristic_function, Vec2_t pos0,
                              Vec2_t pos1, int weight)
{
    const int dx = abs(pos1.x - pos0.x);
    const int dy = abs(pos1.y - pos0.y);

    switch (heuristic_function) {
        case MANHATTAN:
            /* Overestimates distances, because diagonal movement is
             * not taken into account.
             * Good for a 4-connected grid (diagonal movement not allowed)
             */
            return (dx + dy) * weight;
        case EUCLIDEAN:
            /* Underestimates distances, assuming paths can have any angle
             * Can be used f.e. when units can move at any angle.
             */
            return sqrt(dx * dx + dy * dy) * weight;
        case CHEBYSHEV:
            /* Should be used, when diagonal movement is allowed.
             * D * (dx + dy) + (D2 - 2 * D) * MIN(dx, dy)
             * D = 1 and D2 = 1
             * => (dx + dy) - MIN(dx, dy)
             * This is equivalent to MAX(dx, dy)
             */
            return MAX(dx, dy) * weight;
        case OCTILE:
            /* Should be used on an 8-connected grid (diagonal movement allowed)
             * D * (dx + dy) * (D2 - 2 * D) * MIN(dx, dy)
             * D = 1 and D2 = sqrt(2)
             * => (dx + dy) - 0.58 * MIN(dx, dy)
             */
            return (dx + dy - 0.58 * MIN(dx, dy)) * weight;
    }
}

Vec2_t *backtrace(AStarNode_t *end_node, bool_t include_start_node,
                  bool_t include_end_node, size_t *path_length)
{
    Vec2_t temp[255] = {0};
    size_t count = 0;

    /* attach the end node if include_end_node is true */
    AStarNode_t *current_node =
        include_end_node ? end_node : (AStarNode_t *)end_node->parent_node;

    while (current_node->parent_node != NULL) {
        temp[count].x = current_node->position.x;
        temp[count].y = current_node->position.y;
        current_node = (AStarNode_t *)current_node->parent_node;
        count++;
    }

    if (include_start_node) {
        temp[count].x = current_node->position.x;
        temp[count].y = current_node->position.y;
        count++;
    }

    Vec2_t *path = (Vec2_t *)malloc(sizeof(Vec2_t) * count);
    for (int i = 0; i < count; i++) {
        path[i] = temp[i];
    }

    *path_length = count;
    return path;
}
