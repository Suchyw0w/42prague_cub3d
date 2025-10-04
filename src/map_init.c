/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabtan <gabtan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:47:56 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/19 11:38:46 by gabtan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

void	map_width_height(t_map *map)
{
	int	longest;
	int	len;
	int	i;

	i = 0;
	longest = 0;
	len = 0;
	while (map->map_arr[i])
	{
		len = ft_strlen(map->map_arr[i]);
		if (len > longest)
			longest = len;
		i++;
	}
	map->width = longest;
	map->height = i;
}

void	player_position(t_player *player, char token)
{
	if (token == 'N')
	{
		player->plane_x = 0.66;
		player->dir_y = -1;
	}
	if (token == 'S')
	{
		player->plane_x = -0.66;
		player->dir_y = 1;
	}
	if (token == 'E')
	{
		player->dir_x = 1;
		player->plane_y = 0.66;
	}
	if (token == 'W')
	{
		player->dir_x = -1;
		player->plane_y = -0.66;
	}
}

void	create_map_array(int fd, t_vars *vars)
{
	char	*buff;
	t_map	*map;
	int		read_count;

	buff = ft_calloc(sizeof(char), 5000);
	map = (t_map *)ft_calloc(sizeof(t_map), 1);
	vars->map = map;
	if (!map)
	{
		close(fd);
		free_vars_exit("Malloc error\n", vars, EXIT_FAILURE);
	}
	read_count = read(fd, buff, 5000);
	if (read_count < 0 || read_count >= 5000)
	{
		close(fd);
		free_vars_exit("Error reading map\n", vars, EXIT_FAILURE);
	}
	map->map_arr = ft_split(buff, '\n');
	free(buff);
	close(fd);
	check_map(map->map_arr, vars);
	map_width_height(map);
	if (map->height < 3 || map->width < 3)
		free_vars_exit("Map cannot be too small\n", vars, EXIT_FAILURE);
}

t_player	*init_player(int i, int j, char token)
{
	t_player	*player;

	player = (t_player *)ft_calloc(sizeof(t_player), 1);
	player->pos_y = i + 0.5;
	player->pos_x = j + 0.5;
	player->token = token;
	player_position(player, token);
	return (player);
}
