/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	init_player(t_ctx *ctx)
{
	t_scene		*scene;
	t_player	*p;

	scene = &ctx->scene;
	p = &ctx->player;
	p->x = scene->spawn_x + 0.5;
	p->y = scene->spawn_y + 0.5;
	scene->map.grid[scene->spawn_y][scene->spawn_x] = '0';
	p->dir_x = 0;
	p->dir_y = 0;
	if (scene->spawn == 'N')
		p->dir_y = -1;
	else if (scene->spawn == 'S')
		p->dir_y = 1;
	else if (scene->spawn == 'E')
		p->dir_x = 1;
	else
		p->dir_x = -1;
	p->plane_x = -p->dir_y * FOV_PLANE;
	p->plane_y = p->dir_x * FOV_PLANE;
}
