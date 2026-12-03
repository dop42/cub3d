/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   controls.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"
#include <math.h>

void	rotate_player(t_player *p, double angle)
{
	double	old;
	double	c;
	double	s;

	c = cos(angle);
	s = sin(angle);
	old = p->dir_x;
	p->dir_x = p->dir_x * c - p->dir_y * s;
	p->dir_y = old * s + p->dir_y * c;
	old = p->plane_x;
	p->plane_x = p->plane_x * c - p->plane_y * s;
	p->plane_y = old * s + p->plane_y * c;
}

int	get_move_vector(t_ctx *ctx, double *mx, double *my)
{
	t_player	*p;
	double		len;

	p = &ctx->player;
	*mx = (ctx->keys.w - ctx->keys.s) * p->dir_x
		+ (ctx->keys.d - ctx->keys.a) * -p->dir_y;
	*my = (ctx->keys.w - ctx->keys.s) * p->dir_y
		+ (ctx->keys.d - ctx->keys.a) * p->dir_x;
	len = sqrt(*mx * *mx + *my * *my);
	if (len < 1e-9)
		return (0);
	*mx /= len;
	*my /= len;
	return (1);
}

int	update_player(t_ctx *ctx, double dt)
{
	double	mx;
	double	my;
	int		changed;

	changed = 0;
	if (get_move_vector(ctx, &mx, &my))
	{
		move_player(ctx, mx * MOVE_SPEED * dt, my * MOVE_SPEED * dt);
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
