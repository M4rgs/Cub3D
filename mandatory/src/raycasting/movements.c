/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movements.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 01:54:08 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/07 10:29:15 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	move_left(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx - game->player.dir_y * game->player.move_speed;
	new_y = game->player.posy + game->player.dir_x * game->player.move_speed;
	if (game->map[(int)(game->player.posy)][(int)(new_x - \
			game->player.dir_y * 0.4)] != '1')
		game->player.posx = new_x;
	if (game->map[(int)(new_y + game->player.dir_x * \
			0.4)][(int)(game->player.posx)] != '1')
		game->player.posy = new_y;
}

void	move_right(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx + game->player.dir_y * game->player.move_speed;
	new_y = game->player.posy - game->player.dir_x * game->player.move_speed;
	if (game->map[(int)(game->player.posy)][(int)(new_x + \
			game->player.dir_y * 0.4)] != '1')
		game->player.posx = new_x;
	if (game->map[(int)(new_y - game->player.dir_x * \
			0.4)][(int)(game->player.posx)] != '1')
		game->player.posy = new_y;
}

void	move_forward(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx + game->player.dir_x * game->player.move_speed;
	new_y = game->player.posy + game->player.dir_y * game->player.move_speed;
	if (game->map[(int)(game->player.posy)][(int)(new_x + \
			game->player.dir_x * 0.4)] != '1')
		game->player.posx = new_x;
	if (game->map[(int)(new_y + game->player.dir_y * \
			0.4)][(int)(game->player.posx)] != '1')
		game->player.posy = new_y;
}

void	move_backward(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx - game->player.dir_x * game->player.move_speed;
	new_y = game->player.posy - game->player.dir_y * game->player.move_speed;
	if (game->map[(int)(game->player.posy)][(int)(new_x - \
			game->player.dir_x * 0.4)] != '1')
		game->player.posx = new_x;
	if (game->map[(int)(new_y - game->player.dir_y * \
			0.4)][(int)(game->player.posx)] != '1')
		game->player.posy = new_y;
}
