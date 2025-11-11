/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gzafer <gzafer@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 18:37:42 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/10 22:19:49 by gzafer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

static void	free_textures(t_map *map_parser)
{
	if (map_parser->textures_path[NORTH])
		free(map_parser->textures_path[NORTH]);
	if (map_parser->textures_path[SOUTH])
		free(map_parser->textures_path[SOUTH]);
	if (map_parser->textures_path[WEAST])
		free(map_parser->textures_path[WEAST]);
	if (map_parser->textures_path[EAST])
		free(map_parser->textures_path[EAST]);
	if (map_parser->textures_path[DOOR])
		free(map_parser->textures_path[DOOR]);
}

void	ft_free_argus(t_map *map_parser)
{
	int	i;

	i = 0;
	if (map_parser->map_cont)
	{
		while (map_parser->map_cont && map_parser->map_cont[i])
		{
			free(map_parser->map_cont[i]);
			map_parser->map_cont[i] = NULL;
			i++;
		}
		free(map_parser->map_cont);
	}
	i = 0;
	if (map_parser->map)
	{
		while (map_parser->map && map_parser->map[i])
		{
			free(map_parser->map[i]);
			map_parser->map[i] = NULL;
			i++;
		}
		free(map_parser->map);
	}
	free_textures(map_parser);
}

void	destroy_mlx_stuff(t_game *game)
{
	int	i;

	if (game->texture)
	{
		i = 0;
		while (i < 5)
		{
			if (game->texture[i].img)
				mlx_destroy_image(game->mlx, game->texture[i].img);
			i++;
		}
		free(game->texture);
		game->texture = NULL;
	}
	i = 0;
	while (i < 5)
	{
		if (game->ani_img[i])
			mlx_destroy_image(game->mlx, game->ani_img[i]);
		i++;
	}
}

int	clean_game(t_game *game, int e)
{
	destroy_mlx_stuff(game);
	if (game->minimap)
	{
		if (game->minimap->img)
			mlx_destroy_image(game->mlx, game->minimap->img);
		free(game->minimap);
	}
	if (game->img)
		(1) && (mlx_destroy_image(game->mlx, game->img), game->img = NULL);
	if (game->window)
	{
		mlx_destroy_window(game->mlx, game->window);
		game->window = NULL;
	}
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
	if (game->mapc)
		ft_free_argus(game->mapc);
	if (!e)
		ft_putstr_fd("BYE BYE :D\n", 1);
	exit(e);
}
