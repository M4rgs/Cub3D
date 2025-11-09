/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 01:34:37 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/07 16:21:10 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	init_struct(t_map *map_parser, t_game *game, t_anim *anim)
{
	int	i;

	i = -1;
	while (++i < 5)
		map_parser->textures_path[i] = NULL;
	i = -1;
	while (++i < 5)
	{
		game->ani_path[i] = NULL;
		game->ani_img[i] = NULL;
	}
	map_parser->map_cont = NULL;
	map_parser->map = NULL;
	ft_memset(&game->keys, 0, sizeof(t_keys));
	game->anim = anim;
	game->shooting = 0;
	game->anim->frame = 0;
	game->anim->frame_del = 0;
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
	i = -1;
	while (++i < 5)
		game->texture[i].img = NULL;
	i = 0;
	while (i < 5)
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
	game->texture = malloc(sizeof(t_text) * 5);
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
	if (load_anim(game))
		return (1);
	return (0);
}

int	main(int ac, char **av)
{
	t_map	map_parser;
	t_game	game;
	t_anim	anim;

	if (check_map_arg(ac, av))
		return (1);
	init_struct(&map_parser, &game, &anim);
	if (map_check(&map_parser, av[1]))
		return (ft_free_argus(&map_parser), 1);
	if (init_mlx(&map_parser, &game))
		clean_game(&game, 1);
	init_player(&game, map_parser.player_orientation);
	raycasting(&game);
	draw_minimap(&game);
	draw_minimap_player(&game);
	draw_player_direction(&game);
	mlx_put_image_to_window(game.mlx, game.window, game.img, 0, 0);
	mlx_hook(game.window, 2, 1L << 0, key_press, &game);
	mlx_hook(game.window, 3, 1L << 1, key_release, &game);
	mlx_hook(game.window, 6, 1L << 6, mouse_move, &game);
	mlx_hook(game.window, 17, 0, clean_game, &game);
	mlx_loop_hook(game.mlx, game_loop, &game);
	mlx_loop(game.mlx);
	return (0);
}
