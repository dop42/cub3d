/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"
#include <math.h>

/* Distance to the first x and y grid lines and the step direction */
static void	init_step(t_ray *r, t_player *p)
{
	r->step_x = 1;
	r->side_x = (r->map_x + 1.0 - p->x) * r->delta_x;
	if (r->dir_x < 0)
	{
		r->step_x = -1;
		r->side_x = (p->x - r->map_x) * r->delta_x;
	}
	r->step_y = 1;
	r->side_y = (r->map_y + 1.0 - p->y) * r->delta_y;
	if (r->dir_y < 0)
	{
		r->step_y = -1;
		r->side_y = (p->y - r->map_y) * r->delta_y;
	}
}

/* Ray direction for column x and distance between two grid lines */
static void	init_ray(t_ray *r, t_player *p, int x)
{
	double	camera;

	camera = 2.0 * x / (double)WIN_W - 1.0;
	r->dir_x = p->dir_x + p->plane_x * camera;
	r->dir_y = p->dir_y + p->plane_y * camera;
	r->map_x = (int)p->x;
	r->map_y = (int)p->y;
	r->delta_x = 1e30;
	if (r->dir_x != 0)
		r->delta_x = fabs(1.0 / r->dir_x);
	r->delta_y = 1e30;
	if (r->dir_y != 0)
		r->delta_y = fabs(1.0 / r->dir_y);
	init_step(r, p);
}

/* Walk the grid cell by cell until a wall or the void */
static void	run_dda(t_ray *r, t_map *map)
{
	while (1)
	{
		if (r->side_x < r->side_y)
		{
			r->side_x += r->delta_x;
			r->map_x += r->step_x;
			r->side = 0;
		}
		else
		{
			r->side_y += r->delta_y;
			r->map_y += r->step_y;
			r->side = 1;
		}
		r->cell = get_cell(map, r->map_x, r->map_y);
		if (r->cell == '1' || r->cell == ' ')
			return ;
	}
}

void	cast_ray(t_ctx *ctx, t_ray *ray, int x)
{
	init_ray(ray, &ctx->player, x);
	run_dda(ray, &ctx->scene.map);
	if (ray->side == 0)
		ray->perp = ray->side_x - ray->delta_x;
	else
		ray->perp = ray->side_y - ray->delta_y;
	if (ray->perp < 1e-4)
		ray->perp = 1e-4;
}
