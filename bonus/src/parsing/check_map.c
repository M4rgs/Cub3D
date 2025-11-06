/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 00:14:06 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/06 09:33:52 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

int	check_map_char(t_map *map_parser)
{
	int	i;
	int	j;
	int	see;

	i = 0;
	see = 0;
	while (map_parser->map && map_parser->map[i])
	{
		if (is_empty_line(map_parser->map[i]))
		{
			if (see)
				return (1);
		}
		else
			see = 1;
		j = 0;
		while (map_parser->map[i][j])
		{
			if (map_parser->map[i][j] != '1' 
				&& map_parser->map[i][j] != '0'
				&& map_parser->map[i][j] != 'N'
				&& map_parser->map[i][j] != 'W'
				&& map_parser->map[i][j] != 'S'
				&& map_parser->map[i][j] != 'E'
				&& map_parser->map[i][j] != 'D'
				&& !ft_isspace(map_parser->map[i][j]))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}


int	new_squere_map(t_map *map_parser, int number_of_rows)
{
	int		i;
	char	**tmp;

	get_max_len(map_parser);
	tmp = malloc(sizeof(char *) * (number_of_rows + 1));
	if (!tmp)
		return (1);
	i = 0;
	while (map_parser->map && map_parser->map[i])
	{
		tmp[i] = expand_and_pad(map_parser->map[i], map_parser->width);
		if (!tmp[i])
		{
			while (--i >= 0)
				free(tmp[i]);
			free(tmp);
			return (1);
		}
		i++;
	}
	tmp[i] = NULL;
	free_split(map_parser->map);
	map_parser->map = tmp;
	return (0);
}

int	find_player(t_map *map_parser)
{
	int	i;
	int	j;
	int	co;

	co = 0;
	i = -1;
	while (map_parser->map && map_parser->map[++i])
	{
		j = -1;
		while (map_parser->map[i][++j])
		{
			if (map_parser->map[i][j] == 'N' || map_parser->map[i][j] == 'S'
				||map_parser->map[i][j] == 'E' || map_parser->map[i][j] == 'W')
			{
				map_parser->player_x = j;
				map_parser->player_y = i;
				map_parser->player_orientation = map_parser->map[i][j];
				co++;
			}
		}
	}
	if (co != 1)
		return (1);
	else
		return (0);
}

int	check_open_wall(char **test_map)
{
	int	i;
	int	j;

	i = 0;
	while (test_map[i])
	{
		j = 0;
		while (test_map[i][j])
		{
			if ((test_map[i][j] == '0'\
				|| test_map[i][j] == 'N'\
				|| test_map[i][j] == 'D'\
				|| test_map[i][j] == 'S'\
				|| test_map[i][j] == 'N'\
				|| test_map[i][j] == 'E') \
					&& wall_checker(test_map, i, j))
				return (free_split(test_map), 1);
			j++;
		}
		i++;
	}
	return (0);
}

int	check_map_format(t_map *map_parser)
{
	int			start_index;
	int			number_of_rows;
	char		**test_map;

	start_index = 0;
	number_of_rows = get_start_index(map_parser, &start_index);
	map_parser->map = malloc(sizeof(char *) * (number_of_rows + 1));
	if (!map_parser->map)
		return (1);
	copy_map(map_parser, start_index);
	if (check_map_char(map_parser))
		return (ft_putstr_fd(MAP_CONTENT_ERROR, 2), 1);
	if (new_squere_map(map_parser, number_of_rows))
		return (ft_putstr_fd(HEAP_ERROR, 2), 1);
	if (find_player(map_parser))
		return (ft_putstr_fd(PLAYER_ERROR, 2), 1);
	test_map = test_map_create(map_parser->map, number_of_rows);
	if (check_doors(test_map))
		return (ft_putstr_fd(OPEN_DOORS_ERROR, 2), 1);
	if (check_open_wall(test_map))
		return (ft_putstr_fd(OPEN_WALLS_ERROR, 2), 1);
	free_split(test_map);
	return (0);
}
