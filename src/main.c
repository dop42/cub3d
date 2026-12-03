/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

int	main(int argc, char *argv[])
{
	t_ctx	ctx;

	if (argc != 2)
		return (print_error("usage: ./cub3D <scene.cub>"));
	zero_memory(&ctx, sizeof(t_ctx));
	if (parse_scene(&ctx, argv[1]) != 0 || init_game(&ctx) != 0)
	{
		cleanup(&ctx);
		return (1);
	}
	setup_hooks(&ctx);
	mlx_loop(ctx.mlx);
	cleanup(&ctx);
	return (0);
}
