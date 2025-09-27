/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 00:14:06 by tamounir          #+#    #+#             */
/*   Updated: 2025/09/27 02:32:15 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	get_start_index(t_map* map_parser, int *start_index)
{
	int		i;
	char	*trim;

	i = 0;
	while (map_parser->map_cont && map_parser->map_cont[i])
	{
		trim = ft_strtrim(map_parser->map_cont[i], " \t");
		if (!ft_strncmp(trim, "NO ", 3) || !ft_strncmp(trim, "SO ", 3)
			|| !ft_strncmp(trim, "WE ", 3) || !ft_strncmp(trim, "EA ", 3)
			|| !ft_strncmp(trim, "F ", 2) || !ft_strncmp(trim, "C ", 2)
			|| !ft_strncmp(trim, "\n", 1) || !trim[0])
			*start_index = i;
		else
		{
			free(trim);
			break;
		}
		free(trim);
		i++;
	}
	i = ++*(start_index);
	while (map_parser->map_cont && map_parser->map_cont[i])
		i++;
	return (i - *start_index);
}

int	check_map_char(t_map* map_parser)
{
	int	j;
	int	i;

	i = 0;
	while (map_parser->map && map_parser->map[i])
	{
		j = 0;
		while (map_parser->map[i][j])
		{
			if (map_parser->map[i][j] != '1' && map_parser->map[i][j] != '0'
				&& map_parser->map[i][j] != '2'
				&& !ft_isspace(map_parser->map[i][j]) && map_parser->map[i][j] != 'N'
				&& map_parser->map[i][j] != 'W' && map_parser->map[i][j] != 'S'
				&& map_parser->map[i][j] != 'E')
					return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int    new_squere_map(t_map *map_parser, int number_of_rows)
{
    int     i;
    char    **tmp;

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

int	find_player(t_map *map_parser, t_player *player)
{
	int	i;
	int	j;
	int	co;

	co = 0;
	i = 0;
	while (map_parser->map && map_parser->map[i])
	{
		j = 0;
		while (map_parser->map[i][j])
		{
			if (map_parser->map[i][j] == 'N' || map_parser->map[i][j] == 'S'
				||map_parser->map[i][j] == 'E' || map_parser->map[i][j] == 'W')
				{
					player->x = i;
					player->y = j;
					co++;
				}
			j++;
		}
		i++;
	}
	if (co != 1)
		return (1);
	else
		return (0);
}

int	check_map_format(t_map *map_parser)
{
	int			start_index;
	int			number_of_rows;
	t_player	player;

	start_index = 0;
	number_of_rows = get_start_index(map_parser, &start_index);
	map_parser->map = malloc(sizeof(char *) * (number_of_rows + 1));
	if (!map_parser->map)
		return (1);
	copy_map(map_parser, start_index);
	if (check_map_char(map_parser))
		return (ft_putstr_fd("Error\nInvalid map chars\n", 2), 1);
	if (new_squere_map(map_parser, number_of_rows))
		return (ft_putstr_fd("Error\nHeap Problem\n", 2), 1);
	if (find_player(map_parser, &player))
		return (ft_putstr_fd("Error\nPlayer Problem\n", 2), 1);
	return (0);
}

