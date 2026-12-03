/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_values.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

/* Read one decimal component in [0,255], spaces around are allowed */
static int	parse_component(char **str, int *value)
{
	int	digits;

	*str = skip_spaces(*str);
	*value = 0;
	digits = 0;
	while (is_digit(**str))
	{
		*value = *value * 10 + (**str - '0');
		if (*value > 255)
			return (1);
		digits++;
		(*str)++;
	}
	*str = skip_spaces(*str);
	return (digits == 0);
}

int	parse_color(t_scene *scene, char *str, int elem)
{
	int	rgb[3];
	int	i;

	i = 0;
	while (i < 3)
	{
		if (parse_component(&str, &rgb[i]) != 0)
			return (print_error("color must be R,G,B with values in [0,255]"));
		if (i < 2 && *str != ',')
			return (print_error("color must be R,G,B with values in [0,255]"));
		if (i < 2)
			str++;
		i++;
	}
	if (*str)
		return (print_error("unexpected data after color"));
	if (elem == ELEM_FLOOR)
		scene->floor = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	else
		scene->ceiling = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	return (0);
}

int	parse_texture(t_scene *scene, char *str, int id)
{
	char	*end;

	str = skip_spaces(str);
	if (!*str)
		return (print_error("missing texture path"));
	end = str;
	while (*end && *end != ' ')
		end++;
	if (*skip_spaces(end))
		return (print_error_arg("unexpected data after texture path", str));
	*end = '\0';
	if (!has_extension(str, ".xpm"))
		return (print_error_arg("texture must be a .xpm file", str));
	scene->tex_path[id] = str;
	return (0);
}
