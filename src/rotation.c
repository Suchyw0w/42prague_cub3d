/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotation.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osuchane <osuchane@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:48:21 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/12 18:03:59 by osuchane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

void	look_right(t_vars *vars)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = vars->player->dir_x;
	vars->player->dir_x = vars->player->dir_x * cos(0.05) \
		- vars->player->dir_y * sin(0.05);
	vars->player->dir_y = old_dir_x * sin(0.05) \
		+ vars->player->dir_y * cos(0.05);
	old_plane_x = vars->player->plane_x;
	vars->player->plane_x = vars->player->plane_x * cos(0.05) \
		- vars->player->plane_y * sin(0.05);
	vars->player->plane_y = old_plane_x * sin(0.05) + \
		vars->player->plane_y * cos(0.05);
}

void	look_left(t_vars *vars)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = vars->player->dir_x;
	vars->player->dir_x = vars->player->dir_x * \
		cos(-0.05) - vars->player->dir_y * sin(-0.05);
	vars->player->dir_y = old_dir_x * \
		sin(-0.05) + vars->player->dir_y * cos(-0.05);
	old_plane_x = vars->player->plane_x;
	vars->player->plane_x = vars->player->plane_x * \
		cos(-0.05) - vars->player->plane_y * sin(-0.05);
	vars->player->plane_y = old_plane_x * \
		sin(-0.05) + vars->player->plane_y * cos(-0.05);
}
