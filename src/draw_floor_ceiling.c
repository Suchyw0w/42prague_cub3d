/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_floor_ceiling.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osuchane <osuchane@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:47:17 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/12 18:03:07 by osuchane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

void	put_pixel(t_data *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

void	draw_floor(t_vars *vars, int y1, int y2, int x)
{
	int	i;
	int	j;

	i = 0;
	while (i < x)
	{
		j = y1;
		while (j < y2)
		{
			put_pixel(vars->img, i, j, vars->tex->floor);
			j++;
		}
		i++;
	}
}

void	draw_ceiling(t_vars *vars, int y1, int y2, int x)
{
	int	i;
	int	j;

	i = 0;
	while (i < x)
	{
		j = y1;
		while (j < y2)
		{
			put_pixel(vars->img, i, j, vars->tex->ceiling);
			j++;
		}
		i++;
	}
}

t_data	*floor_ceiling(t_vars *vars)
{
	int		w;
	int		h;

	w = WIDTH;
	h = HEIGHT;
	draw_ceiling(vars, 0, h / 2, w);
	draw_floor(vars, h / 2, h, w);
	return (vars->img);
}
