/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

/* Return 1 if line starts with the identifier followed by a space or end */
static int	is_id(char *line, char *id)
{
	size_t	len;

	len = string_length(id);
	if (compare_strings(line, id, len) != 0)
		return (0);
	return (line[len] == ' ' || line[len] == '\0');
}

/* Return the element matching the identifier at the start of line, or -1 */
static int	element_id(char *line)
{
	if (is_id(line, "NO"))
		return (TEX_NO);
	if (is_id(line, "SO"))
		return (TEX_SO);
	if (is_id(line, "WE"))
		return (TEX_WE);
	if (is_id(line, "EA"))
		return (TEX_EA);
	if (is_id(line, "F"))
		return (ELEM_FLOOR);
	if (is_id(line, "C"))
		return (ELEM_CEIL);
	return (-1);
}

/* Return 1 once the four wall textures and both colors are set */
static int	elements_complete(t_scene *scene)
{
	int	required;

	required = (1 << TEX_NO) | (1 << TEX_SO) | (1 << TEX_WE) | (1 << TEX_EA)
		| (1 << ELEM_FLOOR) | (1 << ELEM_CEIL);
	return ((scene->found & required) == required);
}

/* Parse one element line and mark its identifier as found */
static int	parse_element(t_scene *scene, char *line, int id)
{
	if (scene->found & (1 << id))
		return (print_error_arg("duplicate element", line));
	if (id < TEX_COUNT && parse_texture(scene, line + 2, id) != 0)
		return (1);
	if (id >= TEX_COUNT && parse_color(scene, line + 1, id) != 0)
		return (1);
	scene->found |= (1 << id);
	return (0);
}

int	parse_elements(t_scene *scene, char **lines, int *i)
{
	char	*line;
	int		id;

	while (lines[*i])
	{
		line = skip_spaces(lines[*i]);
		id = element_id(line);
		if (id < 0 && *line)
			break ;
		if (id >= 0 && parse_element(scene, line, id) != 0)
			return (1);
		(*i)++;
	}
	if (elements_complete(scene) && lines[*i])
		return (0);
	if (elements_complete(scene))
		return (print_error("missing map in scene file"));
	if (!lines[*i])
		return (print_error("missing element in scene file"));
	line = skip_spaces(lines[*i]);
	if (*line == '1' || *line == '0')
		return (print_error("missing element before the map"));
	return (print_error_arg("invalid line in scene file", lines[*i]));
}
