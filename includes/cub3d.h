/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olshklya <olshklya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 17:43:00 by olshklya          #+#    #+#             */
/*   Updated: 2026/12/13 18:52:37 by olshklya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../libft/libft.h"
# include "../mlx/mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define WIN_W 1280
# define WIN_H 720
# define MOVE_SPEED 0.05
# define ROT_SPEED 0.03
# define WIN_W 1280
# define WIN_H 720
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

typedef enum e_dir
{
	NO,
	SO,
	EA,
	WE
}				t_dir;

typedef enum e_conf
{
	tNO,
	tSO,
	tEA,
	tWE,
	cF,
	cC
}				t_conf;

typedef struct s_player
{
	double		pos_x;
	double		pos_y;
	double		dir_x;
	double		dir_y;
	double		plane_x;
	double		plane_y;
	int			mov_w;
	int			mov_s;
	int			mov_a;
	int			mov_d;
	int			rotate_l;
	int			rotate_r;
}				t_player;

typedef struct s_ray
{
	double		camera_x;
	double		dir_x;
	double		dir_y;
	int			map_x;
	int			map_y;
	double		side_dist_x;
	double		side_dist_y;
	double		delta_dist_x;
	double		delta_dist_y;
	double		perp_dist;
	int			step_x;
	int			step_y;
	int			side;
	int			line_h;
	int			draw_start;
	int			draw_end;
	int			tex_x;
	double		wall_x;
}				t_ray;

typedef struct s_img
{
	void		*img_ptr;
	char		*addr;
	int			bpp;
	int			line_len;
	int			endian;
}				t_img;

typedef struct s_tex
{
	t_img		img;
	char		*path;
	int			width;
	int			height;
}				t_tex;

typedef struct s_map
{
	char		**grid;
	int			width;
	int			height;
	int			floor_color;
	int			ceil_color;
}				t_map;

typedef struct s_cub
{
	void		*mlx;
	void		*win;
	t_img		img;
	t_map		map;
	t_player	player;
	t_ray		ray;
	t_tex		tex[4];
}				t_cub;

// gnl
char			*get_next_line(int fd);
// parsing
/* src/parsing/check.c */
void			free_tgrid(char **tgrid, int height);
char			**dup_grid(t_map map);
int				floodfill(t_map map, char **tgrid, int x, int y);
int				check_chars(t_map map);
/* src/parsing/config2.c */
int				parse_rgb_color(char *line);
int				get_rgb(char *line, int *found, t_conf type, t_cub *cub);
int				verif_conf(int *found);
int				find_id(char *start);
void			clean_fd(int fd);
/* src/parsing/config3.c */
int				process_line(t_cub *cub, char *start, int *found, int *id);
int				parse_lines(t_cub *cub, int fd, int *found, int *id);
int				prcs_conf(t_cub *cub, char *path);
/* src/parsing/config.c */
char			*skip_wspace(char *str);
int				get_conf(char *line, int *found, t_conf type, t_cub *cub);
int				verif_form(char *line);
int				verif_color(char **rgb, int *color);
int				conv_color(char **rgb);
/* src/parsing/pars2.c */
int				check_path(t_cub cub);
int				check_extension(const char *path);
int				find_map(char *line);
char			*to_map(int *fd, const char *path);
int				count_map(const char *path, int *height, int *width);
void			free_map(t_map *map);
/* src/parsing/parse.c */
int				cpy_map(t_map *map, char *line, int i);
int				fill_grid(t_map *map, int fd);
t_map			load_map(const char *path);
void			free_all(t_cub *cub);
int				pars_cub(t_cub *cub, char *path);
/* src/parsing/utils2.c */
int				find_player(t_player *player, t_map *map);
/* src/parsing/utils.c */
char			*clean_n(char *line);
int				check_map(t_cub *cub);
void			free_split(char **split);
void			free_tex(t_cub *cub);

//init

void			init_data(t_cub *cub);
void			init_img(t_img *img);
int				init_mlx(t_cub *cub);
void			init_map(t_map *map);
void			init_tex(t_tex *tex);
void			setup_hooks(t_cub *cub);
int				init_textures(t_cub *cub);
void			free_textures(t_cub *cub);

int				key_press(int key, t_cub *cub);
int				key_release(int key, t_cub *cub);
int				close_window(t_cub *cub);
int				render(t_cub *cub);
void			put_pixel(t_img *img, int x, int y, int color);
void			clean_exit(t_cub *cub, int code);

void			raycast(t_cub *cub);
void			run_dda(t_cub *cub);
void			compute_line(t_ray *r);
void			draw_column(t_cub *cub, int x);
void			draw_background(t_cub *cub);
void			update_player(t_cub *cub);
int				get_tex_index(t_ray *r);
void			compute_tex_x(t_cub *cub);

#endif
