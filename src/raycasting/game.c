/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 10:05:41 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/03 18:28:47 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	rotate_left(t_game *game)
{
	double	old_dir_x;
	double	old_plane_x;

	if (!game)
		return ;
	old_dir_x = game->player.dir_x;
	old_plane_x = game->player.plane_x;
	game->player.dir_x = game->player.dir_x * cos(game->player.rotspeed) - \
		game->player.dir_y * sin(game->player.rotspeed);
	game->player.dir_y = old_dir_x * sin(game->player.rotspeed) + \
		game->player.dir_y * cos(game->player.rotspeed);
	game->player.plane_x = game->player.plane_x * cos(game->player.rotspeed) - \
		game->player.plane_y * sin(game->player.rotspeed);
	game->player.plane_y = old_plane_x * sin(game->player.rotspeed) + \
		game->player.plane_y * cos(game->player.rotspeed);
}

void	rotate_right(t_game *game)
{
	double	old_dir_x;
	double	oldplane_x;

	if (!game)
		return ;
	old_dir_x = game->player.dir_x;
	oldplane_x = game->player.plane_x;
	game->player.dir_x = game->player.dir_x * cos(-game->player.rotspeed) - \
		game->player.dir_y * sin(-game->player.rotspeed);
	game->player.dir_y = old_dir_x * sin(-game->player.rotspeed) + \
		game->player.dir_y * cos(-game->player.rotspeed);
	game->player.plane_x = game->player.plane_x * cos(-game->player.rotspeed) - \
		game->player.plane_y * sin(-game->player.rotspeed);
	game->player.plane_y = oldplane_x * sin(-game->player.rotspeed) + \
		game->player.plane_y * cos(-game->player.rotspeed);
}

void	move_forward(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx + game->player.dir_x * \
		game->player.move_speed;
	new_y = game->player.posy + game->player.dir_y * \
		game->player.move_speed;
	if (game->map[(int)new_y][(int)game->player.posx] != '1')
		game->player.posy = new_y;
	if (game->map[(int)game->player.posy][(int)new_x] != '1')
		game->player.posx = new_x;
}

void	move_backward(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx - game->player.dir_x * \
		game->player.move_speed;
	new_y = game->player.posy - game->player.dir_y * \
		game->player.move_speed;
	if (game->map[(int)new_y][(int)game->player.posx] != '1')
		game->player.posy = new_y;
	if (game->map[(int)game->player.posy][(int)new_x] != '1')
		game->player.posx = new_x;
}

int	key_press(int keycode, t_game *game)
{
	if (!game)
		return (0);
	if (keycode == KEY_W)
		move_forward(game);
	else if (keycode == KEY_S)
		move_backward(game);
	else if (keycode == KEY_A || keycode == LEFT_ARROW)
		rotate_left(game);
	else if (keycode == KEY_D || keycode == RIGHT_ARROW)
		rotate_right(game);
	else if (keycode == KEY_ESC)
		clean_game(game);
	raycasting(game);
	return (0);
}
