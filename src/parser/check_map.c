/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

/* A cell is open when one of its four neighbours is the void */
static int	touches_void(t_map *map, int x, int y)
{
	return (get_cell(map, x - 1, y) == ' '
		|| get_cell(map, x + 1, y) == ' '
		|| get_cell(map, x, y - 1) == ' '
		|| get_cell(map, x, y + 1) == ' ');
}

int	check_map_closed(t_map *map)
{
	int		x;
	int		y;
	char	c;

	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->row_len[y])
		{
			c = map->grid[y][x];
			if (c != '1' && c != ' ' && touches_void(map, x, y))
				return (print_error("map is not closed by walls"));
			x++;
		}
		y++;
	}
	return (0);
}
