#include "life.h"

void	create_board(char *board, int width, int height)
{
	int	pen_x = 0;
	int pen_y = 0;
	int is_down = 0;
	char c;

	while (read(0, &c, 1))
	{
		if (c == 'w' && pen_y > 0)
			pen_y--;
		else if (c == 's' && pen_y < height - 1)
			pen_y++;
		else if (c == 'a' &&  pen_x > 0)
			pen_x--;
		else if (c == 'd' && pen_x < width - 1)
			pen_x++;
		else if (c == 'x')
			is_down = !is_down;

		if (is_down)
			board[(pen_y * width) + pen_x] = 1;
	}
}

int		count_neighbors(char *board, int center_x, int center_y, int width, int height)
{
	int count = 0;
	int y = center_y - 1;

	while (y <= center_y + 1)
	{
		int x = center_x - 1;
		while (x <= center_x + 1)
		{
			if ((x != center_x || y != center_y) && (x >= 0 && x < width && y >= 0 && y < height))
				count += board[(y * width) + x];
			x++;
		}
		y++;
	}
	return (count);
}

void	simulate_step(char *board, char *next_board, int width, int height)
{
	int y = 0;
	while (y < height)
	{
		int x = 0;
		while (x < width)
		{
			int neighbors = count_neighbors(board, x, y, width, height); 
			int index = (y * width) + x;

			if (board[index] == 1 && (neighbors == 2 || neighbors == 3))
				next_board[index] = 1;
			else if (board[index] == 0 && neighbors == 3)
				next_board[index] = 1;
			else
				next_board[index] = 0;
			x++;
		}
		y++;
	}
}

void	print_board(char *board, int width, int height)
{
	int y = 0;
	while (y < height)
	{
		int x = 0;
		while (x < width)
		{
			if (board[(y * width) + x] == 1)
				putchar('O');
			else
				putchar(' ');
			x++;
		}
		putchar('\n');
		y++;
	}
}

int	main(int ac, char **av)
{
	if (ac != 4)
		return (0);

	int width = atoi(av[1]);
	int height = atoi(av[2]);
	int iterations = atoi(av[3]);

	if (width <= 0 || height <= 0 || iterations < 0)
		return (0);

	char *board = calloc((width * height), sizeof(char));
	char *next_board = calloc((width * height), sizeof(char));

	if (!board || !next_board)
	{
		if (board)
			free (board);
		if (next_board)
			free (next_board);
		return (0);
	}

	create_board(board, width, height);

	int i = 0;
	while (i < iterations)
	{
		simulate_step(board, next_board, width, height);

		char *temp = board;
		board = next_board;
		next_board = temp;

		i++;
	}

	print_board(board, width, height);

	free(board);
	free(next_board);

	return (0);
}
