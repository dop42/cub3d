/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

/* Keep the player within the map when crossing walls in the mandatory game */
void	move_player(t_ctx *ctx, double dx, double dy)
{
	double	x;
	double	y;

	x = ctx->player.x + dx;
	y = ctx->player.y + dy;
	if (x >= 0 && x < ctx->scene.map.width
		&& y >= 0 && y < ctx->scene.map.height
		&& get_cell(&ctx->scene.map, (int)x, (int)y) != ' ')
	{
		ctx->player.x = x;
		ctx->player.y = y;
	}
}
