/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:46:16 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/07 09:29:27 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

void	check_before_put(t_game *game, int x, int y, int color)
{
	if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT)
		my_mlx_pixel_put(game, x, y, color);
}


void	draw_minimap_square(t_game *game, int map_x, int map_y, int color)
{
	int	x;
	int	y;
	int	startx;
	int	starty;

	startx = map_x * SCALE;
	starty = map_y * SCALE;
	y = 0;
	while (y < SCALE)
	{
		x = 0;
		while (x < SCALE)
		{
			check_before_put(game, startx + x, starty + y, color);
			x++;
		}
		y++;
	}
}

void	draw_minimap(t_game *game)
{
	int		x;
	int		y;
	char	**map;

	map = game->map;
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == '1')
				draw_minimap_square(game, x, y, MM_WALL_COLOR);
			else if (map[y][x] == '0' || map[y][x] == 'N' || \
					map[y][x] == 'S' || map[y][x] == 'E' || map[y][x] == 'W')
				draw_minimap_square(game, x, y, MM_FLOOR_COLOR);
			else if (map[y][x] == 'D')
				draw_minimap_square(game, x, y, MM_DOOR_CLOSED_COLOR);
			else if (map[y][x] == 'O')
				draw_minimap_square(game, x, y, MM_DOOR_OPEN_COLOR);
			x++;
		}
		y++;
	}
}

void	draw_minimap_player(t_game *game)
{
	int	px;
	int	py;
	int	x;
	int	y;

	px = (int)(game->player.posx * SCALE);
	py = (int)(game->player.posy * SCALE);
	y = -MM_PLAYER_SIZE / 2;
	while (y < MM_PLAYER_SIZE / 2)
	{
		x = -MM_PLAYER_SIZE / 2;
		while (x < MM_PLAYER_SIZE / 2)
		{
			check_before_put(game, px + x, py + y, MM_PLAYER_COLOR);
			x++;
		}
		y++;
	}
}

void	draw_player_direction(t_game *game)
{
	int	i;
	int	px;
	int	py;
	int	dx;
	int	dy;

	px = (int)(game->player.posx * SCALE);
	py = (int)(game->player.posy * SCALE);
	dx = game->player.dir_x * 10;
	dy = game->player.dir_y * 10;
	i = 0;
	while (i < 10)
	{
		check_before_put(game, px + dx * i / 10, py + dy * i / 10, 0xFF0000);
		i++;
	}
}
