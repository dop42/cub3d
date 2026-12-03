/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"
#include <limits.h>

/* Tell whether c is allowed inside the map */
static int	is_map_char(char c)
{
	if (c == ' ' || c == '0' || c == '1')
		return (1);
	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
		return (1);
	return (0);
}

/* Count map rows up to the last non blank line, no blank line inside */
static int	count_rows(char **lines, int *height)
{
	int	i;
	int	last;

	i = 0;
	last = -1;
	while (lines[i])
	{
		if (!is_blank(lines[i]))
		{
			if (last != i - 1)
				return (print_error("map contains an empty line"));
			last = i;
		}
		i++;
	}
	*height = last + 1;
	return (0);
}

/* Record the player spawn, only one is allowed */
static int	set_spawn(t_scene *scene, char c, int x, int y)
{
	if (scene->spawn)
		return (print_error("map must contain exactly one player"));
	scene->spawn = c;
	scene->spawn_x = x;
	scene->spawn_y = y;
	return (0);
}

/* Check every character of one row and store its length */
static int	scan_row(t_scene *scene, int y)
{
	char	*row;
	int		x;

	row = scene->map.grid[y];
	if (string_length(row) > INT_MAX)
		return (print_error("map row is too wide"));
	x = 0;
	while (row[x])
	{
		if (!is_map_char(row[x]))
			return (print_error_arg("invalid character in map", row));
		if (row[x] == 'N' || row[x] == 'S' || row[x] == 'E' || row[x] == 'W')
			if (set_spawn(scene, row[x], x, y) != 0)
				return (1);
		x++;
	}
	scene->map.row_len[y] = x;
	if (x > scene->map.width)
		scene->map.width = x;
	return (0);
}

int	parse_map(t_scene *scene, char **lines, t_arena *arena)
{
	int	y;

	if (count_rows(lines, &scene->map.height) != 0)
		return (1);
	lines[scene->map.height] = NULL;
	scene->map.grid = lines;
	scene->map.row_len = arena_alloc(arena,
			sizeof(int) * scene->map.height);
	if (!scene->map.row_len)
		return (print_error("memory allocation failed"));
	y = 0;
	while (y < scene->map.height)
		if (scan_row(scene, y++) != 0)
			return (1);
	if (!scene->spawn)
		return (print_error("map must contain exactly one player"));
	return (check_map_closed(&scene->map));
}
