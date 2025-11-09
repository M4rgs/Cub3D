/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gzafer <gzafer@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:46:16 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/09 23:54:42 by gzafer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

static int	is_on_screen(int fx, int fy)
{
	return (fx >= 0 && fy >= 0 && fx < SCREEN_WIDTH && fy < SCREEN_HEIGHT);
}

static int	is_not_wall(t_game *game, int fx, int fy)
{
	int		map_x;
	int		map_y;
	char	tile;

	map_x = (fx - game->minimap->offset_x) / game->minimap->scale;
	map_y = (fy - game->minimap->offset_y) / game->minimap->scale;
	if (map_y >= 0 && map_y < game->mapc->height && \
		map_x >= 0 && map_x < game->mapc->width)
	{
		tile = game->map[map_y][map_x];
		return (tile != '1');
	}
	return (0);
}

void	draw_player(t_game *game, int x, int y)
{
	int	px;
	int	py;

	if (!game)
		return ;
	px = game->minimap->offset_x + (int)(game->player.posx * \
		game->minimap->scale);
	py = game->minimap->offset_y + (int)(game->player.posy * \
		game->minimap->scale);
	if (is_on_screen(px + x, py + y) && is_not_wall(game, px + x, py + y))
	{
		check_before_put(game, px + x, py + y, MM_PLAYER_COLOR);
	}
}

void	draw_minimap_player(t_game *game)
{
	int	r;
	int	y;
	int	x;

	if (!game)
		return ;
	r = MM_PLAYER_SIZE / 2;
	y = -r;
	while (y <= r)
	{
		x = -r;
		while (x <= r)
		{
			draw_player(game, x, y);
			x++;
		}
		y++;
	}
}

void	draw_minimap(t_game *game)
{
	int		x;
	int		y;
	int		max_dim;

	if (game->mapc->width > game->mapc->height)
		max_dim = game->mapc->width;
	else
		max_dim = game->mapc->height;
	game->minimap->scale = MINIMAP_SIZE / max_dim;
	game->minimap->scale = MINIMAP_SIZE / max_dim;
	if (game->minimap->scale < 1)
		game->minimap->scale = 1;
	game->minimap->offset_x = 10;
	game->minimap->offset_y = 10;
	y = -1;
	while (game->map[++y])
	{
		x = 0;
		while (game->map[y][x])
		{
			drawing_check(game, x, y, game->map[y][x]);
			x++;
		}
	}
	draw_minimap_player(game);
}
