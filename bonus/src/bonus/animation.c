/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 11:14:18 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/07 16:27:11 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

int	check_gun_tex(t_game *game)
{
	int	i;
	int	fd;

	i = 0;
	while (i < 5)
	{
		fd = open(game->ani_path[i], O_RDONLY);
		if (fd == -1)
			return (ft_putstr_fd(TEXTURE_FILE_ERROR, 2), 1);
		close(fd);
		i++;
	}
	return (0);
}

void	handle_frames(t_game *game)
{
	game->anim->frame_del++;
	if (game->anim->frame_del > 8)
	{
		game->anim->frame++;
		game->anim->frame_del = 0;
		if (game->anim->frame >= 5)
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
	game->ani_path[4] = "textures/anim/5.xpm";
	i = 0;
	if (check_gun_tex(game))
		return (1);
	while (i < 5)
	{
		game->ani_img[i] = mlx_xpm_file_to_image(game->mlx,
				game->ani_path[i], &game->anim->w, &game->anim->h);
		if (!game->ani_img[i])
			return (1);
		i++;
	}
	return (0);
}

void	draw_gun_no_bg_scaled(t_game *game, void *gun_img, int x, int y)
{
	t_gun	g;

	g.orig_w = 64;
	g.orig_h = 64;
	g.w = (int)(g.orig_w * 8.0f);
	g.h = (int)(g.orig_h * 8.0f);
	g.bg = 0x980088;
	g.i_src = (int *)mlx_get_data_addr(gun_img, &game->bits_per_pixel,
			&game->size_len, &game->endian);
	g.i_dst = (int *)mlx_get_data_addr(game->img, &game->bits_per_pixel,
			&game->size_len, &game->endian);
	g.j = 0;
	while (g.j < g.h)
	{
		g.i = -1;
		while (++g.i < g.w)
		{
			g.src_x = (int)(g.i / 8.0f);
			g.src_y = (int)(g.j / 8.0f);
			g.color = g.i_src[g.src_y * g.orig_w + g.src_x];
			if (g.color != g.bg)
				g.i_dst[(y + g.j) * SCREEN_WIDTH + (x + g.i)] = g.color;
		}
		g.j++;
	}
}

void	draw_gun(t_game *game)
{
	draw_gun_no_bg_scaled(game,
		game->ani_img[game->anim->frame],
		SCREEN_WIDTH / 2 - 256,
		SCREEN_HEIGHT - 512);
}
