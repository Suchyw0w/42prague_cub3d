/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osuchane <osuchane@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:47:52 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/12 18:03:37 by osuchane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

int	check_file_extension(char *filename, char *file_ext)
{
	if (ft_strncmp(file_ext, &filename[ft_strlen(filename) \
		- ft_strlen(file_ext)], ft_strlen(file_ext)) != 0)
		return (-1);
	return (0);
}

int	ft_is_token(int c, t_vars *vars)
{
	if (c != '1' && c != '0' && c != ' ' && c != 'N' \
			&& c != 'S' && c != 'W' && c != 'E')
		free_vars_exit("Map error\n", vars, EXIT_FAILURE);
	if (c == 'N' || c == 'S' || c == 'W' || c == 'E')
		return (1);
	else
		return (0);
}

/* check -> there can be no space next to a zero in the map,
otherwise there is a 'hole' in the game*/
static void	check_zeros_norm(char **map, int i, int j, t_vars *vars)
{
	if (i != 0 && map[i - 1][j])
	{
		if (map[i - 1][j] == ' ')
			free_vars_exit("Map error\n", vars, EXIT_FAILURE);
	}
	else
		free_vars_exit("Map error\n", vars, EXIT_FAILURE);
}

void	check_zeros(char **map, int i, int j, t_vars *vars)
{
	if (map[i][j + 1])
	{
		if (map[i][j + 1] == ' ' || map[i][j + 1] == '\n')
			free_vars_exit("Map error\n", vars, EXIT_FAILURE);
	}
	else
		free_vars_exit("Holy wall.\n", vars, EXIT_FAILURE);
	if (map[i][j - 1])
	{
		if (map[i][j - 1] == ' ')
			free_vars_exit("Map error\n", vars, EXIT_FAILURE);
	}
	if (map[i + 1][j])
	{
		if (map[i + 1][j] == ' ')
			free_vars_exit("Map error\n", vars, EXIT_FAILURE);
	}
	else
		free_vars_exit("Map error\n", vars, EXIT_FAILURE);
	check_zeros_norm(map, i, j, vars);
}

/* check map for invalid tokens (i.e. not 0, etc.)
also check walls
*/
void	check_map(char **map, t_vars *vars)
{
	int	i;
	int	j;
	int	player;

	i = 0;
	player = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j] != '\0')
		{
			player += ft_is_token(map[i][j], vars);
			if (player == 1 && !vars->player)
			{
				check_zeros(map, i, j, vars);
				vars->player = init_player(i, j, map[i][j]);
			}
			if (map[i][j] == '0')
				check_zeros(map, i, j, vars);
			j++;
		}
		i++;
	}
	if (player != 1)
		free_vars_exit("Invalid player input.\n", vars, EXIT_FAILURE);
}
