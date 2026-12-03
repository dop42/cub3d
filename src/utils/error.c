/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"
#include <errno.h>
#include <string.h>

int	print_error(char *msg)
{
	write_string_fd("Error\n", 2);
	write_string_fd(msg, 2);
	write_string_fd("\n", 2);
	return (1);
}

int	print_error_arg(char *msg, char *arg)
{
	write_string_fd("Error\n", 2);
	write_string_fd(msg, 2);
	write_string_fd(": ", 2);
	write_string_fd(arg, 2);
	write_string_fd("\n", 2);
	return (1);
}

int	print_error_sys(char *msg, char *arg)
{
	char	*reason;

	reason = strerror(errno);
	write_string_fd("Error\n", 2);
	write_string_fd(msg, 2);
	write_string_fd(": ", 2);
	write_string_fd(arg, 2);
	write_string_fd(": ", 2);
	write_string_fd(reason, 2);
	write_string_fd("\n", 2);
	return (1);
}
