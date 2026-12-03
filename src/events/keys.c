/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	set_key(t_keys *keys, int key, bool state)
{
	if (key == KEY_W)
		keys->w = state;
	else if (key == KEY_A)
		keys->a = state;
	else if (key == KEY_S)
		keys->s = state;
	else if (key == KEY_D)
		keys->d = state;
	else if (key == KEY_LEFT)
		keys->left = state;
	else if (key == KEY_RIGHT)
		keys->right = state;
}

int	key_press(int key, t_ctx *ctx)
{
	if (key == KEY_ESC)
		return (mlx_loop_end(ctx->mlx));
	set_key(&ctx->keys, key, true);
	return (0);
}

int	key_release(int key, t_ctx *ctx)
{
	set_key(&ctx->keys, key, false);
	return (0);
}
