/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotations.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 10:29:48 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/07 10:37:54 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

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
