/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabtan <gabtan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:47:10 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/19 11:39:40 by gabtan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

int	mouse_click(t_vars *vars)
{
	mlx_destroy_window(vars->mlx_ptr, vars->mlx_win);
	free_vars_exit("Program has been closed\n", vars, EXIT_SUCCESS);
	return (0);
}

int	esc(int keycode, t_vars *vars)
{
	if (keycode == ESC_KEY)
	{
		mlx_destroy_window(vars->mlx_ptr, vars->mlx_win);
		free_vars_exit("Program has been closed\n", vars, EXIT_SUCCESS);
	}
	return (0);
}

void	kill_proc(t_vars *vars)
{
	if (vars->mlx_ptr)
	{
		mlx_loop_end(vars->mlx_ptr);
		mlx_destroy_display(vars->mlx_ptr);
		free(vars->mlx_ptr);
	}
}
