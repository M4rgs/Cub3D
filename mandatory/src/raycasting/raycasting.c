/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 01:54:08 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/04 12:35:23 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	wall_drawing(t_game *game, t_ray r, int x, t_wall *wall)
{
	int			y;
	int			ceiling_color;
	int			floor_color;
	int			wall_color;
	t_texinfo	t;

	ceiling_color = rgb_to_int(game->mapc->ceiling_color);
	floor_color = rgb_to_int(game->mapc->floor_color);
	init_texture_info(game, &r, wall, &t);
	if (r.side == 1)
		wall_color = 0x3399FF;
	else
		wall_color = 0x0033CC;
	y = 0;
	while (y < SCREEN_HEIGHT)
	{
		if (y < wall->startdraw)
			my_mlx_pixel_put(game, x, y, ceiling_color);
		else if (y < wall->enddraw)
			// my_mlx_pixel_put(game, x, y, wall_color);
			put_textures(game, &r, &t, x, y);
		else
			my_mlx_pixel_put(game, x, y, floor_color);
		y++;
	}
}

void	raycasting(t_game *game)
{
	int		x;
	t_ray	r;
	t_wall	wall;

	if (!game)
		return ;
	x = 0;
	while (x < SCREEN_WIDTH)
	{
		initialize_ray(game, &r, x);
		check_hit(game, &r);
		check_side(game, &r);
		wall_dimensions(r, &wall.height, &wall.startdraw, &wall.enddraw);
		wall_drawing(game, r, x, &wall);
		x++;
	}
	mlx_put_image_to_window(game->mlx, game->window, game->img, 0, 0);
}
