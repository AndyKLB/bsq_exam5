#include "bsq.h"

void	free_map(Map *map)
{
	if (map->map)
	{
		for (int i = 0; map->map[i]; i++)
		{
			if (map->map[i])
				free(map->map[i]);
		}
		free(map->map);
		map->map = NULL;
	}
}

int	clean_and_return(FILE *file, char *filename, Map *map)
{
	if (map->map)
		free_map(map);
	if (filename)
		fclose(file);
	return (1);
}

int	read_map(Map *map, char *filename)
{
	FILE	*file;
	char	*line;
	size_t	len;
	int		read;

	file = filename ? fopen(filename, "r") : stdin;
	if (!file)
	{
		fprintf(stderr, "fopen error\n");
		return (1);
	}
	if (fscanf(file, "%d %c %c %c\n", &map->height, &map->empty, &map->obst,
			&map->full) != 4)
	{
		fprintf(stderr, "fscanf error\n");
		return (clean_and_return(file, filename, map));
	}
	if (map->empty == map->full || map->empty == map->obst
		|| map->obst == map->full)
		return (clean_and_return(file, filename, map));
	map->map = calloc((map->height + 1), sizeof(char *));
	if (!map->map)
	{
		fprintf(stderr, "calloc error\n");
		return (clean_and_return(file, filename, map));
	}
	map->map[map->height] = NULL;
	for (int i = 0; i < map->height; i++)
	{
		line = NULL;
		len = 0;
		read = getline(&line, &len, file);
		if (read == -1)
		{
			fprintf(stderr, "read error\n");
			return (clean_and_return(file, filename, map));
		}
		if (read > 0)
		{
			if (line[read - 1] == '\n' || line[read - 1] == '\r')
			{
				line[read - 1] = '\0';
				read--;
			}
		}
		if (i == 0)
			map->width = read;
		else if (read != map->width)
		{
			free(line);
			return (clean_and_return(file, filename, map));
		}
		map->map[i] = line;
	}
	if (filename)
		fclose(file);
	return (0);
}

int	is_not_printable(char c)
{
	return (c < 32 || c > 126);
}

int	is_invalid_map(Map *map)
{
	if (map->height <= 0 || map->width <= 0)
		return (1);
	if (is_not_printable(map->empty) || is_not_printable(map->full)
		|| is_not_printable(map->obst))
		return (1);
	for (int i = 0; i < map->height; i++)
	{
		for (int j = 0; j < map->width; j++)
		{
			if (map->map[i][j] != map->empty && map->map[i][j] != map->obst)
				return (1);
		}
	}
	return (0);
}

void	free_matrix(int **matrix, int height)
{
	if (matrix)
	{
		for (int i = 0; i < height; i++)
		{
			if (matrix[i])
				free(matrix[i]);
		}
		free(matrix);
	}
}

int	min3(int a, int b, int c)
{
	return ((a <= b && a <= c) ? a : (b <= c) ? b : c);
}

int	solve_bsq(Map *map)
{
	int	**matrix;
	int	max_size;
	int	best_i;
	int	best_j;
	int	start_i;
	int	start_j;

	max_size = 0;
	best_i = 0;
	best_j = 0;
	matrix = calloc(map->height, sizeof(int *));
	if (!matrix)
	{
		fprintf(stderr, "calloc error\n");
		return (clean_and_return(NULL, NULL, map));
	}
	for (int i = 0; i < map->height; i++)
	{
		matrix[i] = calloc(map->width, sizeof(int));
		if (!matrix[i])
		{
			fprintf(stderr, "calloc error\n");
			free_matrix(matrix, map->height);
			return (clean_and_return(NULL, NULL, map));
		}
	}
	for (int i = 0; i < map->height; i++)
	{
		for (int j = 0; j < map->width; j++)
		{
			if (map->map[i][j] == map->obst)
				matrix[i][j] = 0;
			else if (!i || !j)
				matrix[i][j] = 1;
			else
				matrix[i][j] = min3(matrix[i - 1][j], matrix[i - 1][j - 1],
						matrix[i][j - 1]) + 1;
			if (matrix[i][j] > max_size)
			{
				max_size = matrix[i][j];
				best_i = i;
				best_j = j;
			}
		}
	}
	if (max_size > 0)
	{
		start_i = best_i - max_size + 1;
		start_j = best_j - max_size + 1;
		for (int i = start_i; i <= best_i; i++)
		{
			for (int j = start_j; j <= best_j; j++)
				map->map[i][j] = map->full;
		}
	}
	free_matrix(matrix, map->height);
	return (0);
}

void	print_map(Map *map)
{
	for (int i = 0; i < map->height; i++)
		printf("%s\n", map->map[i]);
}

void	process_file(char *filename)
{
	Map	map;

	map.map = NULL;
	if (read_map(&map, filename) || is_invalid_map(&map))
	{
		free_map(&map);
		fprintf(stderr, "map error\n");
		return ;
	}
	if (solve_bsq(&map))
		return ;
	print_map(&map);
	free_map(&map);
}

int	main(int argc, char **argv)
{
	if (argc == 1)
		process_file(NULL);
	else
		process_file(argv[1]);
	return (0);
}