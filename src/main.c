/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osuchane <osuchane@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:47:48 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/12 18:05:08 by osuchane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

void	init_img(t_vars *vars)
{
	vars->img = (t_data *)malloc(sizeof(t_data));
	vars->img->img = mlx_new_image(vars->mlx_ptr, WIDTH, HEIGHT);
	vars->img->addr = mlx_get_data_addr(vars->img->img, \
					&vars->img->bits_per_pixel, \
					&vars->img->line_length, &vars->img->endian);
}

static t_vars	*init(int fd)
{
	t_vars	*vars;

	vars = (t_vars *)ft_calloc(sizeof(t_vars), 1);
	if (!vars)
	{
		close(fd);
		exit_msg("Error: Malloc error\n", EXIT_FAILURE);
	}
	vars->mlx_ptr = mlx_init();
	if (vars->mlx_ptr == NULL)
	{
		close(fd);
		exit_msg("Error: Failed to init MLX\n", EXIT_FAILURE);
	}
	init_textures(fd, vars);
	create_map_array(fd, vars);
	init_img(vars);
	vars->ray = (t_raycast *)ft_calloc(sizeof(t_raycast), 1);
	return (vars);
}

int	main(int argc, char **argv)
{
	t_vars		*vars;
	int			fd;

	if (argc != 2)
		exit_msg("example: ./cub3D maps/map.cub\n", EXIT_FAILURE);
	if (check_file_extension(argv[1], ".cub") < 0)
		exit_msg("Wrong file extention\n", EXIT_FAILURE);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		exit_msg("Cannot read from file\n", EXIT_FAILURE);
	vars = init(fd);
	vars->mlx_win = mlx_new_window(vars->mlx_ptr, WIDTH, HEIGHT,
			"Cub3D speedrun w/Gabca");
	mlx_loop_hook(vars->mlx_ptr, &render_image, vars);
	mlx_key_hook(vars->mlx_win, player_move, vars);
	mlx_hook(vars->mlx_win, 2, 27, esc, vars);
	mlx_hook(vars->mlx_win, 17, (1L << 17), mouse_click, vars);
	mlx_loop(vars->mlx_ptr);
}
