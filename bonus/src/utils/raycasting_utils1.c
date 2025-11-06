/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_utils1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 10:07:00 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/06 14:42:13 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

static	int	init_player2(t_game *game, char orientation)
{
	if (!game)
		return (0);
	if (orientation == 'E')
	{
		game->player.dir_x = 1;
		game->player.dir_y = 0;
		game->player.plane_x = 0;
		game->player.plane_y = 0.66;
	}
	else if (orientation == 'W')
	{
		game->player.dir_x = -1;
		game->player.dir_y = 0;
		game->player.plane_x = 0;
		game->player.plane_y = -0.66;
	}
	return (1);
}

int	init_player(t_game *game, char orientation)
{
	if (!game || !game->mapc)
		return (0);
	game->player.posx = game->mapc->player_x + 0.5;
	game->player.posy = game->mapc->player_y + 0.5;
	game->player.move_speed = 0.02;
	game->player.rotspeed = 0.03;
	if (orientation == 'N')
	{
		game->player.dir_x = 0;
		game->player.dir_y = -1;
		game->player.plane_x = 0.66;
		game->player.plane_y = 0;
	}
	else if (orientation == 'S')
	{
		game->player.dir_x = 0;
		game->player.dir_y = 1;
		game->player.plane_x = -0.66;
		game->player.plane_y = 0;
	}
	else
		return (init_player2(game, orientation));
	return (1);
}

int	rgb_to_int(int rgb[3])
{
	if (!rgb)
		return (0x000000);
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}

void	my_mlx_pixel_put(t_game *game, int x, int y, int color)
{
	char	*dst;

	dst = game->d_addr + (y * game->size_len + x * (game->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}
