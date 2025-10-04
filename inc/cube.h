/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cube.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osuchane <osuchane@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:49:24 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/12 18:02:17 by osuchane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBE_H
# define CUBE_H

# include <math.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include "../mlx_linux/mlx.h"

//hd
# define WIDTH 1280
# define HEIGHT 720

//keys for linux
# define ESC_KEY 65307
# define LEFT_KEY 65361
# define RIGHT_KEY 65363
# define W_KEY 119
# define A_KEY 97
# define S_KEY 115
# define D_KEY 100

typedef struct s_raycast
{
	double	ray_dir_x;
	double	ray_dir_y;
	double	camera_x;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	float	perp_wall_dist;
	int		map_x;
	int		map_y;
	int		hit;
	int		side;
	int		draw_start;
	int		draw_end;
	double	wall_x;
	int		tex_x;
	double	step;
	double	tex_pos;
	int		step_x;
	int		step_y;
}	t_raycast;

typedef struct s_data {
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	int		width;
	int		height;
}				t_data;

typedef struct s_map {
	int		width;
	int		height;
	char	**map_arr;
}	t_map;

typedef struct s_textures {
	t_data	*north;
	t_data	*south;
	t_data	*west;
	t_data	*east;
	int		floor;
	int		ceiling;
}	t_textures;

typedef struct s_player
{
	double		pos_x;
	double		pos_y;
	double		dir_x;
	double		dir_y;
	double		plane_x;
	double		plane_y;
	int			collide;
	char		token;
}	t_player;

typedef struct s_vars
{
	void		*mlx_ptr;
	void		*mlx_win;
	t_textures	*tex;
	t_map		*map;
	t_player	*player;
	t_data		*img;
	t_raycast	*ray;
}	t_vars;

//raycasting
int				render_image(t_vars *vars);
void			draw_image(int x, t_raycast *ray, t_vars *ptr);
void			ray_hit_wall(t_raycast *ray, t_vars *vars);

//image
t_data			*floor_ceiling(t_vars *vars);
void			put_pixel(t_data *data, int x, int y, int color);

//movement
int				player_move(int keycode, t_vars *vars);
void			player_position(t_player *player, char token);
void			look_left(t_vars *vars);
void			look_right(t_vars *vars);

//map build
int				check_file_extension(char *filename, char *file_ext);
void			init_textures(int fd, t_vars *vars);
void			create_map_array(int fd, t_vars *vars);
void			check_map(char **map, t_vars *vars);
t_player		*init_player(int i, int j, char token);
int				to_hex(char *str);
void			map_width_height(t_map *map);

//utils
void			ft_putstr(char *s);
int				ft_strlen(char *str);
void			exit_msg(char *msg, int exit_code);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
char			*get_next_line(int fd);
char			**ft_split(char const *s, char c);
char			*ft_strdup(char *s);
int				ft_atoi(const char *str);
void			*ft_calloc(size_t n, size_t size);
char			*skip_spaces(char *line);
char			*ft_strtrim(char *s1, char *set);

//memory
void			free_vars_exit(char *msg, t_vars *vars, int exit_code);

//mlx
void			kill_proc(t_vars *vars);
int				mouse_click(t_vars *vars);
int				esc(int keycode, t_vars *vars);

#endif