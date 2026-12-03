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
/* The player may only stand on floor cells */
static int	can_walk(t_ctx *ctx, double x, double y)
{
	return (get_cell(&ctx->scene.map, (int)x, (int)y) == '0');
}

/* Keep the camera WALL_MARGIN away from walls in the direction of motion */
static double	margin(double d)
{
	if (d < 0)
		return (-WALL_MARGIN);
	return (WALL_MARGIN);
}

/* Move one axis at a time so a wall never lets the player cut a corner */
static void	try_move(t_ctx *ctx, double dx, double dy)
{
	t_player	*p;

	p = &ctx->player;
	if (dx != 0 && can_walk(ctx, p->x + dx + margin(dx), p->y))
		p->x += dx;
	if (dy != 0 && can_walk(ctx, p->x, p->y + dy + margin(dy)))
		p->y += dy;
}

int	update_player(t_ctx *ctx, double dt)
{
	double	mx;
	double	my;
	int		changed;

	changed = 0;
	if (get_move_vector(ctx, &mx, &my))
	{
		try_move(ctx, mx * MOVE_SPEED * dt, my * MOVE_SPEED * dt);
		changed = 1;
	}
	if (ctx->keys.left != ctx->keys.right)
	{
		if (ctx->keys.right)
			rotate_player(&ctx->player, ROT_SPEED * dt);
		else
			rotate_player(&ctx->player, -ROT_SPEED * dt);
		changed = 1;
	}
	return (changed);
}
