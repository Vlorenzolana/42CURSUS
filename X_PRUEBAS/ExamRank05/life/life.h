#ifndef LIFE_H
# define LIFE_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

void create_board(char *board, int width, int height);
void print_board(char *board, int width, int height);
void simulate_step(char *board, char *next_board, int width, int height);
int count_neighbors(char *board, int center_x, int center_y, int width, int height);

#endif
