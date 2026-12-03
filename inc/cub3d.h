/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmouta-g <lmouta-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:36:55 by lmouta-g          #+#    #+#             */
/*   Updated: 2026/10/11 20:36:55 by lmouta-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../libs/libft/includes/libft.h"
# include "../libs/minilibx-linux/mlx.h"
# include <stdbool.h>

# define WIN_W 1280
# define WIN_H 720
# define WIN_TITLE "cub3D"

# define MOVE_SPEED 3.0
# define ROT_SPEED 2.2
# define FOV_PLANE 0.66
# define MAX_DT 0.05
# define TEX_COUNT 4

# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

# define EV_KEY_PRESS 2
# define EV_KEY_RELEASE 3
# define EV_FOCUS_OUT 10
# define EV_EXPOSE 12
# define EV_DESTROY 17
# define MASK_KEY_PRESS 1
# define MASK_KEY_RELEASE 2
# define MASK_EXPOSE 32768
# define MASK_STRUCTURE 131072
# define MASK_FOCUS 2097152

typedef enum e_elem
{
	TEX_NO,
	TEX_SO,
	TEX_WE,
	TEX_EA,
	ELEM_FLOOR,
	ELEM_CEIL,
}	t_elem;

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_map
{
	char	**grid;
	int		*row_len;
	int		width;
	int		height;
}	t_map;

typedef struct s_scene
{
	char	*tex_path[TEX_COUNT];
	int		floor;
	int		ceiling;
	int		found;
	char	spawn;
	int		spawn_x;
	int		spawn_y;
	t_map	map;
}	t_scene;

typedef struct s_player
{
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_keys
{
	bool	w;
	bool	a;
	bool	s;
	bool	d;
	bool	left;
	bool	right;
}	t_keys;

typedef struct s_ray
{
	double	dir_x;
	double	dir_y;
	double	side_x;
	double	side_y;
	double	delta_x;
	double	delta_y;
	double	perp;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
	char	cell;
}	t_ray;

typedef struct s_column
{
	t_img	*tex;
	int		height;
	int		start;
	int		end;
	int		tex_x;
	double	step;
}	t_column;

typedef struct s_ctx
{
	t_arena		*arena;
	t_scene		scene;
	t_player	player;
	t_keys		keys;
	void		*mlx;
	void		*win;
	t_img		frame;
	t_img		tex[TEX_COUNT];
	long		last_time;
	bool		redraw;
}	t_ctx;

/* Parser */
/* Check the extension, read the file and parse elements then map */
int		parse_scene(t_ctx *ctx, char *path);
/* Read the whole scene file into the arena, split into lines */
char	**read_scene_file(t_ctx *ctx, char *path);
/* Parse texture and color lines until the first map line */
int		parse_elements(t_scene *scene, char **lines, int *i);
/* Store the single texture path that follows a texture identifier */
int		parse_texture(t_scene *scene, char *str, int id);
/* Parse a "R,G,B" color into the floor or ceiling slot */
int		parse_color(t_scene *scene, char *str, int elem);
/* Validate map rows, characters and player, then check it is closed */
int		parse_map(t_scene *scene, char **lines, t_arena *arena);
/* Return 0 if every walkable cell is surrounded by walls */
int		check_map_closed(t_map *map);

/* Init */
/* Connect to X, load textures, open the window and the frame image */
int		init_game(t_ctx *ctx);
/* Place the player on its spawn cell facing the spawn direction */
void	init_player(t_ctx *ctx);

/* Render */
/* Cast one ray per screen column and draw the textured walls */
void	render_scene(t_ctx *ctx);
/* Draw a full frame and push it to the window */
void	render_frame(t_ctx *ctx);
/* Cast the ray of screen column x through the map (DDA) */
void	cast_ray(t_ctx *ctx, t_ray *ray, int x);
/* Draw ceiling, textured wall slice and floor of column x */
void	draw_column(t_ctx *ctx, t_ray *ray, int x);
/* Write one pixel into an image, ignoring out of bounds coordinates */
void	put_pixel(t_img *img, int x, int y, int color);

/* Events */
/* Register every window hook and the main loop hook */
void	setup_hooks(t_ctx *ctx);
/* Key pressed: quit on ESC, otherwise mark the key as held */
int		key_press(int key, t_ctx *ctx);
/* Key released: mark the key as not held */
int		key_release(int key, t_ctx *ctx);
/* Update the held state of a movement or rotation key */
void	set_key(t_keys *keys, int key, bool state);
/* Apply a movement step to the player position */
void	move_player(t_ctx *ctx, double dx, double dy);
/* Move and rotate the player from held keys, return 1 if it changed */
int		update_player(t_ctx *ctx, double dt);
/* Rotate the direction and camera plane by angle radians */
void	rotate_player(t_player *p, double angle);
/* Sum the held movement keys into a unit direction vector */
int		get_move_vector(t_ctx *ctx, double *mx, double *my);
/* Compute elapsed time, update the player and redraw if needed */
int		game_loop(t_ctx *ctx);
/* Stop the mlx loop so main can free everything */
int		close_window(t_ctx *ctx);

/* Utils */
/* Print "Error" and an explanation on stderr, return 1 */
int		print_error(char *msg);
/* Print "Error" and "msg: arg" on stderr, return 1 */
int		print_error_arg(char *msg, char *arg);
/* Print "Error" and "msg: arg: strerror(errno)" on stderr, return 1 */
int		print_error_sys(char *msg, char *arg);
/* Free every mlx resource and the arena */
void	cleanup(t_ctx *ctx);
/* Skip the spaces at the start of str */
char	*skip_spaces(char *str);
/* Return 1 if the line is empty or only made of spaces */
int		is_blank(char *str);
/* Return 1 if the file name ends with ext and has a name before it */
int		has_extension(char *path, char *ext);
/* Return the map cell at (x, y), or a space outside of the grid */
char	get_cell(t_map *map, int x, int y);
/* Current time in microseconds */
long	get_time_us(void);

#endif
