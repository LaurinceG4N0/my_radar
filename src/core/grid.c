/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating grid
*/

#include "my_radar.h"

int get_cell(sfVector2f *pos)
{
    int col = pos->x / CELL;
    int row = pos->y / CELL;

    col = col < 0 ? 0 : col;
    row = row < 0 ? 0 : row;
    col = col >= GRID_W ? GRID_W - 1 : col;
    row = row >= GRID_H ? GRID_H - 1 : row;
    return row * GRID_W + col;
}

void grid_move(aircraft_node_t **grid, aircraft_node_t *node)
{
    int cell = get_cell(&node->curr->position);

    if (cell == node->cell)
        return;
    grid_remove(grid, node);
    node->cell = cell;
    node->cell_prev = NULL;
    node->cell_next = grid[cell];
    if (grid[cell])
        grid[cell]->cell_prev = node;
    grid[cell] = node;
}

void grid_remove(aircraft_node_t **grid, aircraft_node_t *node)
{
    if (node->cell < 0)
        return;
    if (node->cell_prev)
        node->cell_prev->cell_next = node->cell_next;
    else
        grid[node->cell] = node->cell_next;
    if (node->cell_next)
        node->cell_next->cell_prev = node->cell_prev;
    node->cell = -1;
}
