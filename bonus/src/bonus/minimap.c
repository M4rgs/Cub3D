/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gzafer <gzafer@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 20:16:30 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/10 23:47:37 by gzafer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

void	put_pixel_to_img(t_minimap *m, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= m->size || y >= m->size)
		return ;
	dst = m->addr + (y * m->line_len + x * (m->bpp / 8));
	*(unsigned int *)dst = color;
}

void	draw_minimap_frame(t_minimap *m, int color, int thickness)
{
	int	i;
	int	x;
	int	y;

	i = 0;
	while (i < thickness)
	{
		x = i;
		while (x < m->size - i)
		{
			put_pixel_to_img(m, x, i, color);
			put_pixel_to_img(m, x, m->size - 1 - i, color);
			x++;
		}
		y = i;
		while (y < m->size - i)
		{
			put_pixel_to_img(m, i, y, color);
			put_pixel_to_img(m, m->size - 1 - i, y, color);
			y++;
		}
		i++;
	}
}

void	draw_minimap_player(t_game *game, int half, int r, int dy)
{
	int		dx;
	float	map_x;
	float	map_y;

	while (dy <= r)
	{
		dx = -r;
		while (dx <= r)
		{
			if (dx * dx + dy * dy <= r * r)
			{
				map_x = (half + dx - half) / game->minimap->scale + \
					game->player.posx;
				map_y = (half + dy - half) / game->minimap->scale + \
					game->player.posy;
				if (map_x >= 0 && map_y >= 0 && map_x < game->mapc->width
					&& map_y < game->mapc->height
					&& game->mapc->map[(int)map_y][(int)map_x] != '1')
					put_pixel_to_img(game->minimap, half + dx, half + dy, \
						0xFF0066);
			}
			dx++;
		}
		dy++;
	}
}

void	draw_mapgrid(t_game *game, int x, int y, int half)
{
	float	map_x;
	float	map_y;
	int		color;

	map_x = (x - half) / game->minimap->scale + game->player.posx;
	map_y = (y - half) / game->minimap->scale + game->player.posy;
	color = 0x000000;
	if (map_x >= 0 && map_y >= 0
		&& map_x < game->mapc->width
		&& map_y < game->mapc->height)
	{
		if (game->mapc->map[(int)map_y][(int)map_x] == '1')
			color = 0x000066;
		else if (game->mapc->map[(int)map_y][(int)map_x] == 'D')
			color = 0x003366;
		else
			color = 0xFFFFFF;
	}
	put_pixel_to_img(game->minimap, x, y, color);
}

void	draw_minimap(t_game *game)
{
	int	x;
	int	y;
	int	half;

	half = game->minimap->size / 2;
	y = 0;
	while (y < game->minimap->size)
	{
		x = 0;
		while (x < game->minimap->size)
		{
			draw_mapgrid(game, x, y, half);
			x++;
		}
		y++;
	}
	draw_minimap_player(game, half, 6, -6);
	draw_minimap_frame(game->minimap, 0xFFFFFF, 3);
}
