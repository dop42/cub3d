/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_column.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"
#include <math.h>

/* Pick the texture of the face hit: the one the player is looking at */
static t_img	*select_texture(t_ctx *ctx, t_ray *r)
{
	if (r->side == 0 && r->dir_x > 0)
		return (&ctx->tex[TEX_EA]);
	if (r->side == 0)
		return (&ctx->tex[TEX_WE]);
	if (r->dir_y > 0)
		return (&ctx->tex[TEX_SO]);
	return (&ctx->tex[TEX_NO]);
}

/* Compute the wall slice bounds and the texture column to sample */
static void	init_column(t_ctx *ctx, t_ray *r, t_column *col)
{
	double	wall_x;

	col->tex = select_texture(ctx, r);
	col->height = (int)(WIN_H / r->perp);
	col->start = WIN_H / 2 - col->height / 2;
	col->end = col->start + col->height;
	if (r->side == 0)
		wall_x = ctx->player.y + r->perp * r->dir_y;
	else
		wall_x = ctx->player.x + r->perp * r->dir_x;
	wall_x -= floor(wall_x);
	col->tex_x = (int)(wall_x * col->tex->width);
	if ((r->side == 0 && r->dir_x < 0) || (r->side == 1 && r->dir_y > 0))
		col->tex_x = col->tex->width - col->tex_x - 1;
	if (col->tex_x < 0)
		col->tex_x = 0;
	if (col->tex_x >= col->tex->width)
		col->tex_x = col->tex->width - 1;
	col->step = (double)col->tex->height / col->height;
}

/* Read the color of the texture pixel (x, y) */
static int	tex_pixel(t_img *tex, int x, int y)
{
	if (y < 0)
		y = 0;
	if (y >= tex->height)
		y = tex->height - 1;
	return (*(unsigned int *)(tex->addr + y * tex->line_len
		+ x * (tex->bpp / 8)));
}

void	put_pixel(t_img *img, int x, int y, int color)
{
	if (x < 0 || y < 0 || x >= img->width || y >= img->height)
		return ;
	*(unsigned int *)(img->addr + y * img->line_len
			+ x * (img->bpp / 8)) = color;
}

void	draw_column(t_ctx *ctx, t_ray *ray, int x)
{
	t_column	col;
	int			y;
	int			color;

	init_column(ctx, ray, &col);
	y = 0;
	while (y < WIN_H)
	{
		if (y < col.start)
			color = ctx->scene.ceiling;
		else if (y >= col.end)
			color = ctx->scene.floor;
		else
			color = tex_pixel(col.tex, col.tex_x,
					(int)((y - col.start) * col.step));
		put_pixel(&ctx->frame, x, y, color);
		y++;
	}
}
