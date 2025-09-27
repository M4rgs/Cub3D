/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 01:34:37 by tamounir          #+#    #+#             */
/*   Updated: 2025/09/27 04:37:20 by tamounir         ###   ########.fr       */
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

int	init_mlx(t_map *map_parser, t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (ft_putstr_fd("Error\nMlx initialize faild !\n", 2), 1);
	game->window = mlx_new_window(game->mlx, 1280, 720, "cub3D");
	if (!game->window)
		return (mlx_destroy_display(game->mlx), \
			ft_putstr_fd("Error\nFailed loading window !\n", 2), 1);
	return (0);
}

int	close_game(t_game *game)
{
	exit(0);
	return (0);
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
		return (1);
	mlx_hook(game.window, 17, 0, close_game, &map_parser);
	ft_free_argus(&map_parser);
	return (0);
}
