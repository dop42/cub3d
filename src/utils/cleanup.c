/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	cleanup(t_ctx *ctx)
{
	int	i;

	i = 0;
	while (ctx->mlx && i < TEX_COUNT)
	{
		if (ctx->tex[i].ptr)
			mlx_destroy_image(ctx->mlx, ctx->tex[i].ptr);
		i++;
	}
	if (ctx->frame.ptr)
		mlx_destroy_image(ctx->mlx, ctx->frame.ptr);
	if (ctx->win)
		mlx_destroy_window(ctx->mlx, ctx->win);
	if (ctx->mlx)
	{
		mlx_destroy_display(ctx->mlx);
		free(ctx->mlx);
	}
	destroy_arena(ctx->arena);
}
