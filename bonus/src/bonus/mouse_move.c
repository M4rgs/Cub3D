/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_move.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gzafer <gzafer@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 13:44:15 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/09 23:47:12 by gzafer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

void	check_before_put(t_game *game, int x, int y, int color)
{
	if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT)
		my_mlx_pixel_put(game, x, y, color);
}

void	drawing_check(t_game *game, int x, int y, char c)
{
	if (c == '1')
		draw_minimap_square(game, x, y, MM_WALL_COLOR);
	else if (c == '0' || c == 'N' || c == 'S' || \
		c == 'E' || c == 'W')
		draw_minimap_square(game, x, y, MM_FLOOR_COLOR);
	else if (c == 'D')
		draw_minimap_square(game, x, y, MM_DOOR_CLOSED_COLOR);
	else if (c == 'O')
		draw_minimap_square(game, x, y, MM_DOOR_OPEN_COLOR);
}

void	init_minimap(t_game *game)
{
	game->minimap = malloc(sizeof(t_minimap));
	if (!game->minimap)
		return ;
	game->minimap->scale = 40;
	game->minimap->offset_x = 20;
	game->minimap->offset_y = 20;
}

void	draw_minimap_square(t_game *game, int map_x, int map_y, int color)
{
	int	x;
	int	y;
	int	startx;
	int	starty;

	startx = game->minimap->offset_x + map_x * game->minimap->scale;
	starty = game->minimap->offset_y + map_y * game->minimap->scale;
	y = 0;
	if (!game->minimap)
		return ;
	while (y < game->minimap->scale)
	{
		x = 0;
		while (x < game->minimap->scale)
		{
			my_mlx_pixel_put(game, startx + x, starty + y, color);
			x++;
		}
		y++;
	}
}

int	mouse_move(int x, int y, t_game *game)
{
	static int	prev_x = -1;

	(void)y;
	if (prev_x == -1)
		prev_x = x;
	else if (x > prev_x)
		rotate_left(game);
	else if (x < prev_x)
		rotate_right(game);
	prev_x = x;
	return (0);
}
