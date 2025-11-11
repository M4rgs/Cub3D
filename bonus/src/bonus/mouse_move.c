/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_move.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 13:44:15 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/11 12:32:16 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

int	init_minimap(t_game *game)
{
	game->minimap = malloc(sizeof(t_minimap));
	if (!game->minimap)
		return (1);
	game->minimap->img = mlx_new_image(game->mlx,
			MINIWINDOW_SIZE, MINIWINDOW_SIZE);
	game->minimap->addr = mlx_get_data_addr(game->minimap->img,
			&game->minimap->bpp,
			&game->minimap->line_len, &game->minimap->endian);
	game->minimap->scale = 20;
	game->minimap->size = MINIWINDOW_SIZE;
	return (0);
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
