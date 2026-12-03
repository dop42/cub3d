/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>

/* Read fd until the end, counting bytes and lines, return -1 on error */
static ssize_t	count_bytes(int fd, size_t *size, size_t *lines)
{
	char	buf[4096];
	ssize_t	ret;
	ssize_t	i;

	ret = read(fd, buf, sizeof(buf));
	while (ret > 0)
	{
		if ((size_t)ret >= SIZE_MAX - *size)
		{
			errno = EOVERFLOW;
			return (-1);
		}
		i = 0;
		while (i < ret)
			if (buf[i++] == '\n')
				(*lines)++;
		*size += ret;
		ret = read(fd, buf, sizeof(buf));
	}
	return (ret);
}

/* First pass: measure the file so the arena can be sized exactly */
static int	measure_file(char *path, size_t *size, size_t *lines)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (print_error_sys("cannot open scene file", path));
	*size = 0;
	*lines = 1;
	if (count_bytes(fd, size, lines) < 0)
	{
		print_error_sys("cannot read scene file", path);
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

/* Second pass: load the whole file as a NUL terminated arena string */
static char	*load_file(char *path, size_t size, t_arena *arena)
{
	char	*content;
	ssize_t	ret;
	size_t	total;
	int		fd;

	content = arena_alloc(arena, size + 1);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (print_error_sys("cannot open scene file", path), NULL);
	total = 0;
	ret = 1;
	while (total < size && ret > 0)
	{
		ret = read(fd, content + total, size - total);
		if (ret > 0)
			total += ret;
	}
	close(fd);
	if (ret < 0)
		return (print_error_arg("cannot read scene file", path), NULL);
	content[total] = '\0';
	if (string_length(content) != total)
		return (print_error("scene file contains a NUL byte"), NULL);
	return (content);
}

/* Cut the content on every newline, empty lines are kept */
static char	**split_lines(char *content, size_t count, t_arena *arena)
{
	char	**lines;
	size_t	i;

	lines = arena_alloc(arena, sizeof(char *) * (count + 1));
	i = 0;
	lines[i++] = content;
	while (*content && i < count)
	{
		if (*content == '\n')
		{
			*content = '\0';
			lines[i++] = content + 1;
		}
		content++;
	}
	lines[i] = NULL;
	return (lines);
}

char	**read_scene_file(t_ctx *ctx, char *path)
{
	size_t	size;
	size_t	count;
	size_t	row_size;
	size_t	padding;
	char	*content;

	if (measure_file(path, &size, &count) != 0)
		return (NULL);
	row_size = sizeof(char *) + sizeof(int);
	padding = 1 + 3 * sizeof(void *);
	if (count > INT_MAX || size > SIZE_MAX - padding
		|| count + 1 > (SIZE_MAX - size - padding) / row_size)
		return (print_error("scene file is too large"), NULL);
	ctx->arena = create_arena(size + padding + (count + 1) * row_size);
	if (!ctx->arena)
		return (print_error("memory allocation failed"), NULL);
	content = load_file(path, size, ctx->arena);
	if (!content)
		return (NULL);
	return (split_lines(content, count, ctx->arena));
}
