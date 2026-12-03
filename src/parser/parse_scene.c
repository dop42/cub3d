/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

int	parse_scene(t_ctx *ctx, char *path)
{
	char	**lines;
	int		i;

	if (!has_extension(path, ".cub"))
		return (print_error_arg("scene file must have the .cub extension",
				path));
	lines = read_scene_file(ctx, path);
	if (!lines)
		return (1);
	ctx->scene.floor = -1;
	ctx->scene.ceiling = -1;
	i = 0;
	if (parse_elements(&ctx->scene, lines, &i) != 0)
		return (1);
	return (parse_map(&ctx->scene, lines + i, ctx->arena));
}
