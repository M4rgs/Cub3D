/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gzafer <gzafer@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 10:05:41 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/06 13:57:45 by gzafer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	close_window(t_game *game)
{
	if (game->img)
		mlx_destroy_image(game->mlx, game->img);
	if (game->window)
		mlx_destroy_window(game->mlx, game->window);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	exit(0);
	return (0);
}

int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_W)
		game->keys.w = 1;
	if (keycode == LEFT_SHIFT)
		game->keys.sh = 1;
	else if (keycode == KEY_S)
		game->keys.s = 1;
	else if (keycode == KEY_D)
		game->keys.a = 1;
	else if (keycode == KEY_A)
		game->keys.d = 1;
	else if (keycode == RIGHT_ARROW)
		game->keys.left = 1;
	else if (keycode == LEFT_ARROW)
		game->keys.right = 1;
	else if (keycode == KEY_ESC)
		clean_game(game);
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	if (keycode == KEY_W)
		game->keys.w = 0;
	if (keycode == LEFT_SHIFT)
	{
		game->keys.sh = 0;
		game->player.move_speed = 0.02;
	}
	else if (keycode == KEY_S)
		game->keys.s = 0;
	else if (keycode == KEY_D)
		game->keys.a = 0;
	else if (keycode == KEY_A)
		game->keys.d = 0;
	else if (keycode == RIGHT_ARROW)
		game->keys.left = 0;
	else if (keycode == LEFT_ARROW)
		game->keys.right = 0;
	return (0);
}

int	game_loop(t_game *game)
{
	if (game->keys.w)
		move_forward(game);
	if (game->keys.s)
		move_backward(game);
	if (game->keys.a)
		move_left(game);
	if (game->keys.d)
		move_right(game);
	if (game->keys.sh)
		game->player.move_speed = 0.05;
	if (game->keys.left)
		rotate_left(game);
	if (game->keys.right)
		rotate_right(game);
	raycasting(game);
	mlx_put_image_to_window(game->mlx, game->window, game->img, 0, 0);
	return (0);
}
