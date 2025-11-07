/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 11:14:18 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/07 12:36:52 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

void	handle_frames(t_game *game)
{
	game->anim->frame_del++;
	if (game->anim->frame_del > 5)
	{
		game->anim->frame++;
		game->anim->frame_del = 0;
		if (game->anim->frame >= 4)
		{
			game->anim->frame = 0;
			game->shooting = 0;
		}
	}
}

int	load_anim(t_game *game)
{
	int	i;

	game->ani_path[0] = "textures/anim/1.xpm";
	game->ani_path[1] = "textures/anim/2.xpm";
	game->ani_path[2] = "textures/anim/3.xpm";
	game->ani_path[3] = "textures/anim/4.xpm";
	i = 0;
	while (i < 4)
	{
		game->ani_img[i] = mlx_xpm_file_to_image(game->mlx,
				game->ani_path[i], &game->anim->w, &game->anim->h);
		if (!game->ani_img[i])
			return (1);
		i++;
	}
	return (0);
}

void	draw_gun_no_bg(t_game *game, void *gun_img, int x, int y)
{
	t_gun	g;

	g.w = 64;
	g.h = 64;
	g.bg = 0x980088;
	g.src = (int *)mlx_get_data_addr(gun_img, &game->bits_per_pixel,
			&game->size_len, &game->endian);
	g.dst = (int *)mlx_get_data_addr(game->img, &game->bits_per_pixel,
			&game->size_len, &game->endian);
	g.j = 0;
	while (g.j < g.h)
	{
		g.i = 0;
		while (g.i < g.w)
		{
			g.color = g.src[g.j * g.w + g.i];
			if (g.color != g.bg)
				g.dst[(y + g.j) * SCREEN_WIDTH + (x + g.i)] = g.color;
			g.i++;
		}
		g.j++;
	}
}

void	draw_gun(t_game *game)
{
	draw_gun_no_bg(game,
		game->ani_img[game->anim->frame],
		SCREEN_WIDTH / 2 - game->anim->w / 2,
		SCREEN_HEIGHT - game->anim->h);
}
