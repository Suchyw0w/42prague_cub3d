/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osuchane <osuchane@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:47:23 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/12 18:03:41 by osuchane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

static void	destroy_free_img(t_data *img, t_vars *vars)
{
	if (img->img != 0x0)
		mlx_destroy_image(vars->mlx_ptr, img->img);
	free(img);
}

static void	free_texture(t_textures *tex, t_vars *vars)
{
	if (tex->north)
		destroy_free_img(tex->north, vars);
	if (tex->south)
		destroy_free_img(tex->south, vars);
	if (tex->east)
		destroy_free_img(tex->east, vars);
	if (tex->west)
		destroy_free_img(tex->west, vars);
	free(tex);
}

static void	free_map(t_map *map)
{
	int	i;

	i = 0;
	while (map->map_arr[i])
	{
		free(map->map_arr[i]);
		i++;
	}
	free(map->map_arr);
	free(map);
}

void	free_vars_exit(char *msg, t_vars *vars, int exit_code)
{
	if (vars->tex)
		free_texture(vars->tex, vars);
	if (vars->map)
		free_map(vars->map);
	if (vars->player)
		free(vars->player);
	if (vars->img)
		destroy_free_img(vars->img, vars);
	if (vars->ray)
		free(vars->ray);
	kill_proc(vars);
	free(vars);
	exit_msg(msg, exit_code);
}
