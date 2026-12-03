/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"
#include <fcntl.h>

/* Load one xpm texture and fetch its pixel buffer */
static int	load_texture(t_ctx *ctx, t_img *img, char *path)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (print_error_sys("cannot open texture", path));
	close(fd);
	img->ptr = mlx_xpm_file_to_image(ctx->mlx, path, &img->width,
			&img->height);
	if (!img->ptr)
		return (print_error_arg("invalid xpm texture", path));
	img->addr = mlx_get_data_addr(img->ptr, &img->bpp, &img->line_len,
			&img->endian);
	if (!img->addr || img->width <= 0 || img->height <= 0)
		return (print_error_arg("invalid xpm texture", path));
	return (0);
}

/* Load every texture given in the scene file */
static int	load_textures(t_ctx *ctx)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (load_texture(ctx, &ctx->tex[i], ctx->scene.tex_path[i]) != 0)
			return (1);
		i++;
	}
	return (0);
}

/* Create the image every frame is drawn into */
static int	create_frame(t_ctx *ctx)
{
	t_img	*img;

	img = &ctx->frame;
	img->ptr = mlx_new_image(ctx->mlx, WIN_W, WIN_H);
	if (!img->ptr)
		return (print_error("cannot create the frame image"));
	img->addr = mlx_get_data_addr(img->ptr, &img->bpp, &img->line_len,
			&img->endian);
	img->width = WIN_W;
	img->height = WIN_H;
	return (0);
}

int	init_game(t_ctx *ctx)
{
	init_player(ctx);
	ctx->mlx = mlx_init();
	if (!ctx->mlx)
		return (print_error("cannot connect to the X server"));
	if (load_textures(ctx) != 0)
		return (1);
	if (create_frame(ctx) != 0)
		return (1);
	ctx->win = mlx_new_window(ctx->mlx, WIN_W, WIN_H, WIN_TITLE);
	if (!ctx->win)
		return (print_error("cannot open the window"));
	ctx->last_time = get_time_us();
	ctx->redraw = true;
	return (0);
}
