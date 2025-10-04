/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osuchane <osuchane@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:48:15 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/12 18:03:55 by osuchane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

static void	set_y_vectors(t_raycast *ray, t_vars *vars)
{
	if (ray->ray_dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = ((float)(sqrt(1 + (ray->ray_dir_x * \
		ray->ray_dir_x) / (ray->ray_dir_y * ray->ray_dir_y)))) * \
		(vars->player->pos_y - ray->map_y);
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = ((float)(sqrt(1 + (ray->ray_dir_x * \
		ray->ray_dir_x) / (ray->ray_dir_y * ray->ray_dir_y)))) * \
		(ray->map_y - vars->player->pos_y + 1.0);
	}
}

static void	set_x_vectors(t_raycast *ray, t_vars *vars)
{
	if (ray->ray_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = ((float)(sqrt(1 + (ray->ray_dir_y * \
		ray->ray_dir_y) / (ray->ray_dir_x * ray->ray_dir_x)))) * \
		(vars->player->pos_x - ray->map_x);
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = ((float)(sqrt(1 + (ray->ray_dir_y * \
		ray->ray_dir_y) / (ray->ray_dir_x * ray->ray_dir_x)))) * \
		(ray->map_x - vars->player->pos_x + 1.0);
	}
}

static void	find_wall_coord(t_raycast *ray, t_vars *vars)
{
	if (ray->side == 0)
		ray->perp_wall_dist = \
			(ray->map_x - vars->player->pos_x + \
			(1 - ray->step_x) / 2) / ray->ray_dir_x;
	else
		ray->perp_wall_dist = (ray->map_y - vars->player->pos_y + \
			(1 - ray->step_y) / 2) / ray->ray_dir_y;
	ray->draw_start = -(HEIGHT / ray->perp_wall_dist) / 2 + HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = (HEIGHT / ray->perp_wall_dist) / 2 + HEIGHT / 2;
	if (ray->draw_end >= HEIGHT)
		ray->draw_end = HEIGHT - 1;
	if (ray->side == 0)
		ray->wall_x = vars->player->pos_y + \
			ray->perp_wall_dist * ray->ray_dir_y;
	else
		ray->wall_x = vars->player->pos_x + \
			ray->perp_wall_dist * ray->ray_dir_x;
	ray->wall_x -= floor(ray->wall_x);
	ray->tex_x = (int)(ray->wall_x * (double)vars->tex->north->height);
	if (ray->side == 0 && ray->ray_dir_x > 0)
		ray->tex_x = vars->tex->north->height - ray->tex_x - 1;
	if (ray->side == 1 && ray->ray_dir_y < 0)
		ray->tex_x = vars->tex->north->height - ray->tex_x - 1;
}

static void	raycast(t_raycast *ray, t_vars *vars)
{
	int	x;

	x = 0;
	while (x < WIDTH)
	{
		ray->ray_dir_x = vars->player->dir_x + \
			0.66 * vars->player->dir_y * (2 * x / (float)WIDTH - 1) * -1;
		ray->ray_dir_y = vars->player->dir_y + \
			0.66 * vars->player->dir_x * (2 * x / (float)WIDTH - 1);
		ray->map_x = (int)vars->player->pos_x;
		ray->map_y = (int)vars->player->pos_y;
		set_x_vectors(ray, vars);
		set_y_vectors(ray, vars);
		ray_hit_wall(ray, vars);
		find_wall_coord(ray, vars);
		ray->step = 1.0 * vars->tex->north->height / \
				(int)(HEIGHT / ray->perp_wall_dist);
		ray->tex_pos = (ray->draw_start - HEIGHT / 2 + \
				(int)(HEIGHT / ray->perp_wall_dist) / 2) * ray->step;
		draw_image(x, ray, vars);
		x++;
	}
}

int	render_image(t_vars *vars)
{
	t_data		*image;

	image = floor_ceiling(vars);
	raycast(vars->ray, vars);
	mlx_put_image_to_window(vars->mlx_ptr, vars->mlx_win, image->img, 0, 0);
	vars->img = image;
	return (0);
}
