/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_doors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 09:20:41 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/07 09:29:59 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

static int	valid_door_position(char **map, int y, int x)
{
	if (map[y][x - 1] == '1' && map[y][x + 1] == '1')
		return (1);
	if (map[y - 1][x] == '1' && map[y + 1][x] == '1')
		return (1);
	return (0);
}

int	check_doors(char **map)
{
	int	y;
	int	x;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'D')
			{
				if (!valid_door_position(map, y, x))
					return (free_split(map), 1);
			}
			x++;
		}
		y++;
	}
	return (0);
}

void	interact_with_door(t_game *game)
{
	int	dx;
	int	dy;

	dx = (int)(game->player.posx + game->player.dir_x);
	dy = (int)(game->player.posy + game->player.dir_y);
	if (game->mapc->map[dy][dx] == 'D')
		game->mapc->map[dy][dx] = 'd';
	else if (game->mapc->map[dy][dx] == 'd')
		game->mapc->map[dy][dx] = 'D';
}
