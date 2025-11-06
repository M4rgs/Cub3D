/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 04:07:02 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/06 19:23:10 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

int	get_start_index(t_map *map_parser, int *start_index)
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
			break ;
		}
		free(trim);
		i++;
	}
	i = ++*(start_index);
	while (map_parser->map_cont && map_parser->map_cont[i])
		i++;
	return (i - *start_index);
}

char	**test_map_create(char **array, int rows)
{
	char	**tmp;
	int		i;

	tmp = malloc(sizeof(char *) * (rows + 1));
	if (!tmp)
		return (NULL);
	i = 0;
	while (i < rows)
	{
		tmp[i] = ft_strdup(array[i]);
		i++;
	}
	tmp[i] = NULL;
	return (tmp);
}

void	free_split(char **split)
{
	int	i;

	i = 0;
	while (split && split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

int	count_file_lines(char *file)
{
	int		fd;
	int		count;
	char	*line;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (-1);
	count = 0;
	line = get_next_line(fd);
	while (line)
	{
		count++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

int	numlen(int n)
{
	int	i;

	i = 0;
	while (1)
	{
		i++;
		n = n / 10;
		if (n == 0)
			break ;
	}
	return (i);
}
