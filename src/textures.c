/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osuchane <osuchane@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:48:31 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/12 18:04:08 by osuchane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

static void	free_holder(char *holder, t_vars *vars, char *exit)
{
	free(holder);
	free_vars_exit(exit, vars, EXIT_FAILURE);
}

static t_data	*assign_texture(t_vars *vars, char *file, char *holder)
{
	t_data	*img;

	if (check_file_extension(file, ".xpm") < 0)
		free_holder(holder, vars, "xpm file expected\n");
	img = (t_data *)ft_calloc(sizeof(t_data), 1);
	if (!img)
		free_holder(holder, vars, "Malloc error\n");
	file = skip_spaces(file);
	img->img = mlx_xpm_file_to_image(vars->mlx_ptr, file, &img->width, \
		&img->height);
	if (img->img != 0x0)
		img->addr = mlx_get_data_addr(img->img, &img->bits_per_pixel, \
			&img->line_length, &img->endian);
	if (img->width != 64 || img->height != 64)
	{
		if (img->img != 0x0)
			mlx_destroy_image(vars->mlx_ptr, img->img);
		free(img);
		free_holder(holder, vars, "Error xpm file\n");
	}
	return (img);
}

static void	check_textures(t_vars *vars)
{
	if (!vars->tex->north->img || !vars->tex->south->img \
		|| !vars->tex->east->img || !vars->tex->west->img)
		free_vars_exit("Error: Invalid texture\n", vars, EXIT_FAILURE);
	if (vars->tex->floor < 0 || vars->tex->ceiling < 0)
		free_vars_exit("Error: Invalid rgb color\n", vars, EXIT_FAILURE);
}

static void	assign_texture_ptr(t_textures *ptr, char *holder, t_vars *vars)
{
	if (ft_strncmp("NO ", holder, 3) == 0)
		ptr->north = assign_texture(vars, &holder[3], holder);
	else if (ft_strncmp("SO ", holder, 3) == 0)
		ptr->south = assign_texture(vars, &holder[3], holder);
	else if (ft_strncmp("WE ", holder, 3) == 0)
		ptr->west = assign_texture(vars, &holder[3], holder);
	else if (ft_strncmp("EA ", holder, 3) == 0)
		ptr->east = assign_texture(vars, &holder[3], holder);
	else if (ft_strncmp("F ", holder, 2) == 0)
		ptr->floor = to_hex(&holder[2]);
	else if (ft_strncmp("C ", holder, 2) == 0)
		ptr->ceiling = to_hex(&holder[2]);
	else
	{
		free(holder);
		free_vars_exit("Error: Invalid texture\n", vars, EXIT_FAILURE);
	}
}

/*Assigns and creates img pointers to the xpm files, converts rgb to hex*/
void	init_textures(int fd, t_vars *vars)
{
	t_textures	*ptr;
	int			i;
	char		*holder;

	ptr = (t_textures *)ft_calloc(sizeof(t_textures), 1);
	vars->tex = ptr;
	i = 0;
	while (i < 6)
	{
		holder = get_next_line(fd);
		while (ft_strlen(holder) < 2)
			holder = get_next_line(fd);
		assign_texture_ptr(ptr, holder, vars);
		free(holder);
		i++;
	}
	check_textures(vars);
}
