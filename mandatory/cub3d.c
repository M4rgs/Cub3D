/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 01:34:37 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/07 16:09:36 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_struct(t_map *map_parser, t_game *game)
{
	int	i;

	i = -1;
	while (++i < 4)
		map_parser->textures_path[i] = NULL;
	i = -1;
	map_parser->map_cont = NULL;
	map_parser->map = NULL;
	ft_memset(&game->keys, 0, sizeof(t_keys));
	game->mlx = NULL;
    game->window = NULL;
    game->img = NULL;
    game->texture = NULL;
    game->mapc = NULL;
}

int	check_map_arg(int ac, char **av)
{
	int	i;
	int	fd;

	i = 0;
	if (ac != 2)
	{
		return (ft_putstr_fd(PARAM_ERROR, 2), 1);
		return (1);
	}
	while (av[1][i])
		i++;
	if (ft_strncmp(".cub", &av[1][ft_strlen(av[1]) - 4], 4))
	{
		ft_putstr_fd(EXTANTION_ERROR, 2);
		return (1);
	}
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
		return (ft_putstr_fd(ERROR_MAP_NOT_FOUND, 2), -1);
	close(fd);
	return (0);
}

int	xpm_init(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		game->texture[i].img = NULL;
		i++;
	}
	i = 0;
	while (i < 4)
	{
		game->texture[i].img = mlx_xpm_file_to_image(game->mlx,
				game->mapc->textures_path[i], &game->texture[i].width,
				&game->texture[i].height);
		if (!game->texture[i].img)
			return (1);
		game->texture[i].d_addr = mlx_get_data_addr(game->texture[i].img,
				&game->texture[i].bits_per_pixel, &game->texture[i].size_len,
				&game->texture[i].endian);
		i++;
	}
	return (0);
}

int	init_mlx(t_map *map_parser, t_game *game)
{
	game->mapc = map_parser;
	game->map = map_parser->map;
	game->texture = malloc(sizeof(t_text) * 4);
	if (!game->texture)
		return (1);
	game->mlx = mlx_init();
	if (!game->mlx)
		return (ft_putstr_fd(MLX_INIT_ERROR, 2), 1);
	game->window = mlx_new_window(game->mlx, \
			SCREEN_WIDTH, SCREEN_HEIGHT, "cub3D");
	if (!game->window)
		return (ft_putstr_fd(MLX_WINDOW_ERROR, 2), 1);
	if (xpm_init(game))
		return (1);
	game->img = mlx_new_image(game->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!game->img)
		return (1);
	game->d_addr = mlx_get_data_addr(game->img, &game->bits_per_pixel,
			&game->size_len, &game->endian);
	return (0);
}

int	main(int ac, char **av)
{
	t_map	map_parser;
	t_game	game;

	if (check_map_arg(ac, av))
		return (1);
	init_struct(&map_parser, &game);
	if (map_check(&map_parser, av[1]))
		return (ft_free_argus(&map_parser), 1);
	if (init_mlx(&map_parser, &game))
		clean_game(&game, 1);
	init_player(&game, map_parser.player_orientation);
	raycasting(&game);
	mlx_put_image_to_window(game.mlx, game.window, game.img, 0, 0);
	mlx_hook(game.window, 2, 1L << 0, key_press, &game);
	mlx_hook(game.window, 3, 1L << 1, key_release, &game);
	mlx_hook(game.window, 17, 0, clean_game, &game);
	mlx_loop_hook(game.mlx, game_loop, &game);
	mlx_loop(game.mlx);
	return (0);
}
