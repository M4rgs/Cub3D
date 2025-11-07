/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 01:54:08 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/07 10:37:12 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

void	wall_drawing(t_game *game, t_ray r, int x, t_wall *wall)
{
	int			y;
	int			text_color;
	t_texinfo	t;

	init_texture_info(game, &r, wall, &t);
	y = 0;
	while (y < SCREEN_HEIGHT)
	{
		if (y < wall->startdraw)
			my_mlx_pixel_put(game, x, y, \
				rgb_to_int(game->mapc->ceiling_color));
		else if (y < wall->enddraw)
		{
			text_color = put_textures(&r, &t);
			my_mlx_pixel_put(game, x, y, text_color);
		}
		else
			my_mlx_pixel_put(game, x, y, \
				rgb_to_int(game->mapc->floor_color));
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
