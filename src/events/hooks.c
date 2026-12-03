/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

/* Window shown again (restored, uncovered): the frame must be redrawn */
static int	expose_window(t_ctx *ctx)
{
	ctx->redraw = true;
	return (0);
}

/* Focus lost: release every key so the player does not keep moving */
static int	focus_out(t_ctx *ctx)
{
	zero_memory(&ctx->keys, sizeof(t_keys));
	return (0);
}

int	close_window(t_ctx *ctx)
{
	mlx_loop_end(ctx->mlx);
	return (0);
}

int	game_loop(t_ctx *ctx)
{
	long	now;
	double	dt;

	now = get_time_us();
	dt = (now - ctx->last_time) / 1000000.0;
	ctx->last_time = now;
	if (dt > MAX_DT)
		dt = MAX_DT;
	if (update_player(ctx, dt))
		ctx->redraw = true;
	if (ctx->redraw)
	{
		render_frame(ctx);
		ctx->redraw = false;
	}
	return (0);
}

void	setup_hooks(t_ctx *ctx)
{
	mlx_hook(ctx->win, EV_KEY_PRESS, MASK_KEY_PRESS, key_press, ctx);
	mlx_hook(ctx->win, EV_KEY_RELEASE, MASK_KEY_RELEASE, key_release, ctx);
	mlx_hook(ctx->win, EV_DESTROY, MASK_STRUCTURE, close_window, ctx);
	mlx_hook(ctx->win, EV_EXPOSE, MASK_EXPOSE, expose_window, ctx);
	mlx_hook(ctx->win, EV_FOCUS_OUT, MASK_FOCUS, focus_out, ctx);
	mlx_loop_hook(ctx->mlx, game_loop, ctx);
}
