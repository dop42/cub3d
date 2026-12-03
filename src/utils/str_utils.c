/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

char	*skip_spaces(char *str)
{
	while (*str == ' ')
		str++;
	return (str);
}

int	is_blank(char *str)
{
	return (*skip_spaces(str) == '\0');
}

int	has_extension(char *path, char *ext)
{
	size_t	len;
	size_t	ext_len;

	len = string_length(path);
	ext_len = string_length(ext);
	if (len <= ext_len || path[len - ext_len - 1] == '/')
		return (0);
	return (compare_strings(path + len - ext_len, ext, ext_len + 1) == 0);
}
