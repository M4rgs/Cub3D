/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils1.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 00:53:57 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/06 09:29:21 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

char	*expand_and_pad(char *src, int width)
{
	int		i;
	int		j;
	int		k;
	char	*dst;

	dst = malloc(width + 1);
	if (!dst)
		return (NULL);
	i = -1;
	j = 0;
	while (src[++i] && j < width)
	{
		if (src[i] == '\t')
		{
			k = -1;
			while (++k < 4 && j < width)
				dst[j++] = ' ';
		}
		else
			dst[j++] = src[i];
	}
	while (j < width)
		dst[j++] = ' ';
	dst[j] = '\0';
	return (dst);
}

void	get_max_len(t_map *map_parser)
{
	int	r;
	int	i;
	int	j;
	int	count;

	i = 0;
	r = 0;
	while (map_parser->map && map_parser->map[i])
	{
		j = 0;
		count = 0;
		while (map_parser->map[i][j])
		{
			if (map_parser->map[i][j] == '\t')
				count += 4;
			else
				count++;
			j++;
		}
		if (count > r)
			r = count;
		i++;
	}
	map_parser->height = i;
	map_parser->width = r;
}

int	copy_map(t_map *map_parser, int index)
{
	int	j;

	j = 0;
	while (map_parser->map_cont && map_parser->map_cont[index])
	{
		map_parser->map[j] = ft_strdup(map_parser->map_cont[index]);
		index++;
		j++;
	}
	map_parser->map[j] = NULL;
	return (0);
}

int	wall_checker(char **arr, int y, int x)
{
	int	up;
	int	down;
	int	right;
	int	left;

	if (y < 0 || x < 0 || !arr[y] || (arr[y] && !arr[y][x]))
		return (1);
	else if (arr[y][x] == '1')
		return (0);
	arr[y][x] = '1';
	up = wall_checker(arr, y - 1, x);
	down = wall_checker(arr, y + 1, x);
	right = wall_checker(arr, y, x + 1);
	left = wall_checker(arr, y, x - 1);
	return (up || down || right || left);
}

int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (!ft_isspace(line[i]))
			return (0);
		i++;
	}
	return (1);
}
