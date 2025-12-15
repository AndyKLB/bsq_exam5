#ifndef BSQ_H
# define BSQ_H

# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct
{
	int height, width;
	char empty, obst, full;
	char	**map;
}			Map;

void		free_map(Map *map);
int			clean_and_return(FILE *file, char *filename, Map *map);
int			read_map(Map *map, char *filename);
int			is_not_printable(char c);
int			is_invalid_map(Map *map);
void		free_matrix(int **matrix, int height);
int			min3(int a, int b, int c);
int			solve_bsq(Map *map);
void		print_map(Map *map);
void		process_file(char *filename);

#endif