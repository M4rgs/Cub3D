/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gzafer <gzafer@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 01:34:37 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/01 19:09:53 by gzafer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_struct(t_map *map_parser)
{
	int	i;

	i = -1;
	while (++i < 4)
		map_parser->textures_path[i] = NULL;
	i = -1;
	map_parser->map_cont = NULL;
}

int	check_map_arg(int ac, char **av)
{
	int	i;
	int	fd;

	i = 0;
	if (ac != 2)
	{
		ft_putstr_fd("Error\nWrong parametres, try <", 2);
		ft_putstr_fd(av[0], 2);
		ft_putstr_fd(" map.cub>", 2);
		return (1);
	}
	while (av[1][i])
		i++;
	if (ft_strncmp(".cub", &av[1][ft_strlen(av[1]) - 4], 4))
	{
		ft_putstr_fd("Error\nInvalid map extantion '.cub'", 2);
		return (1);
	}
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
	{
		perror(av[1]);
		return (-1);
	}
	return (0);
}

int	xpm_init(t_game *game)
{
	int	i;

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
	game->texture =  malloc(sizeof(t_text) * 4);
	if (!game->texture)
		return (1);
	game->mlx = mlx_init();
	if (!game->mlx)
		return (ft_putstr_fd("Error\nMlx initialize faild !\n", 2), 1);
	game->window = mlx_new_window(game->mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "cub3D");
	if (!game->window)
		return (mlx_destroy_display(game->mlx), \
			ft_putstr_fd("Error\nFailed loading window !\n", 2), 1);
	if (xpm_init(game))
		return (1);
	game->img = mlx_new_image(game->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	game->d_addr = mlx_get_data_addr(game->img, &game->bits_per_pixel,
			&game->size_len, &game->endian);
	return (0);
}

void rotate_left(t_game *game)
{
    double old_dir_x;
    double old_plane_x;

	if (!game)
		return;
	old_dir_x = game->player.dir_x;
	old_plane_x = game->player.plane_x;
    game->player.dir_x = game->player.dir_x * cos(game->player.rot_speed) - game->player.dir_y * sin(game->player.rot_speed);
    game->player.dir_y = old_dir_x * sin(game->player.rot_speed) + game->player.dir_y * cos(game->player.rot_speed);
    game->player.plane_x = game->player.plane_x * cos(game->player.rot_speed) - game->player.plane_y * sin(game->player.rot_speed);
    game->player.plane_y = old_plane_x * sin(game->player.rot_speed) + game->player.plane_y * cos(game->player.rot_speed);
}

void rotate_right(t_game *game)
{
    double old_dir_x;
    double old_plane_x;

	if (!game)
		return;
	old_dir_x = game->player.dir_x;
	old_plane_x = game->player.plane_x;
    game->player.dir_x = game->player.dir_x * cos(-game->player.rot_speed) - game->player.dir_y * sin(-game->player.rot_speed);
    game->player.dir_y = old_dir_x * sin(-game->player.rot_speed) + game->player.dir_y * cos(-game->player.rot_speed);
    game->player.plane_x = game->player.plane_x * cos(-game->player.rot_speed) - game->player.plane_y * sin(-game->player.rot_speed);
    game->player.plane_y = old_plane_x * sin(-game->player.rot_speed) + game->player.plane_y * cos(-game->player.rot_speed);
}

int key_press(int keycode, t_game *game)
{
	if (!game)
		return 0;
    else if (keycode == KEY_A)
        rotate_left(game);
    else if (keycode == KEY_D)
        rotate_right(game);
	else if (keycode == KEY_ESC)
        exit(0);
	raycasting(game);
    return 0;
}


int	main(int ac, char **av)
{
	t_map	map_parser;
	t_game	game;

	if (check_map_arg(ac, av))
		return (1);
	init_struct(&map_parser);
	if (map_check(&map_parser, av[1]))
		return (ft_free_argus(&map_parser), 1);
	if (init_mlx(&map_parser, &game))
		return (ft_free_argus(&map_parser), 1);
	if (!init_player(&game, map_parser.player_orientation))
		return (ft_free_argus(&map_parser), 1);
	raycasting(&game);
	mlx_put_image_to_window(game.mlx, game.window, game.img, 0, 0);
	mlx_hook(game.window, 2, 1L<<0, key_press, &game);
	mlx_loop(game.mlx);
	ft_free_argus(&map_parser);
	return (0);
}


