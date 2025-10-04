/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osuchane <osuchane@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:48:02 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/12 18:03:46 by osuchane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

static void	move_backward(t_vars *vars)
{
	if (vars->map->map_arr[(int)vars->player->pos_y][(int) \
		(vars->player->pos_x - vars->player->dir_x * 0.2)] != '1')
		vars->player->pos_x -= vars->player->dir_x * 0.2;
	if (vars->map->map_arr[(int)(vars->player->pos_y - vars->player->dir_y \
		* 0.2)][(int)(vars->player->pos_x)] != '1')
		vars->player->pos_y -= vars->player->dir_y * 0.2;
}

static void	move_forward(t_vars *vars)
{
	if (vars->map->map_arr[(int)vars->player->pos_y][(int) \
		(vars->player->pos_x + vars->player->dir_x * 0.2)] != '1')
		vars->player->pos_x += vars->player->dir_x * 0.2;
	if (vars->map->map_arr[(int)(vars->player->pos_y + vars->player->dir_y \
		* 0.2)][(int)(vars->player->pos_x)] != '1')
		vars->player->pos_y += vars->player->dir_y * 0.2;
}

static void	move_left(t_vars *vars)
{
	if (vars->map->map_arr[(int)vars->player->pos_y][(int) \
		(vars->player->pos_x - vars->player->plane_x * 0.2)] != '1')
		vars->player->pos_x -= vars->player->plane_x * 0.2;
	if (vars->map->map_arr[(int)(vars->player->pos_y - \
		vars->player->plane_y * 0.2)][(int)(vars->player->pos_x)] != '1')
		vars->player->pos_y -= vars->player->plane_y * 0.2;
}

static void	move_right(t_vars *vars)
{
	if (vars->map->map_arr[(int)vars->player->pos_y][(int) \
		(vars->player->pos_x + vars->player->plane_x * 0.2)] != '1')
		vars->player->pos_x += vars->player->plane_x * 0.2;
	if (vars->map->map_arr[(int)(vars->player->pos_y + \
		vars->player->plane_y * 0.2)][(int)(vars->player->pos_x)] != '1')
		vars->player->pos_y += vars->player->plane_y * 0.2;
}

int	player_move(int keycode, t_vars *vars)
{
	if (keycode == W_KEY)
		move_forward(vars);
	if (keycode == S_KEY)
		move_backward(vars);
	if (keycode == A_KEY)
		move_left(vars);
	if (keycode == D_KEY)
		move_right(vars);
	if (keycode == LEFT_KEY)
		look_left(vars);
	if (keycode == RIGHT_KEY)
		look_right(vars);
	return (0);
}
