/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 04:54:03 by tamounir          #+#    #+#             */
/*   Updated: 2025/09/26 06:07:59 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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

int	check_rgbDigits(char **splitted)
{
	int		j;
	int		i;

	i = 0;
	while (splitted[i])
	{
		if (splitted[i][0] == '\0')
        	return (1);
		if (ft_atoi(splitted[i]) < 0 || ft_atoi(splitted[i]) > 255)
			return (-1);
		j = 0;
		while (splitted[i][j])
		{
			if (!ft_isdigit(splitted[i][j]) && !ft_isspace(splitted[i][j]))
				return (-1);
			j++;
		}
		i++;
	}
	if (i != 3)
		return (-1);
	return (0);
}

int check_rgp(int *counRgb, char *line, t_map *map_parser, char *cont)
{
    char    **splitted;
    char    *trim;
    int     i;

    trim = ft_strtrim(line, cont);
	splitted = ft_split(trim, ',');
    i = 0;
    free(trim);
    if (check_rgbDigits(splitted))
        return (free_split(splitted), 1);
    while (splitted[i])
    {
        if (cont[0] == 'F')
            map_parser->floor_color[i] = ft_atoi(splitted[i]);
        else if (cont[0] == 'C')
            map_parser->ceiling_color[i] = ft_atoi(splitted[i]);
        i++;
    }
    (*counRgb)++;
    free_split(splitted);
    return (0);
}

int check_rgb(t_map *map_parser)
{
	int		i;
	int		j;
	char	*trim;

	i = -1;
	j = 0;
	while (map_parser->map_cont && map_parser->map_cont[++i])
	{
		trim = ft_strtrim(map_parser->map_cont[i], " \t\n");
		if (!ft_strncmp(trim, "F ", 2))
        {
            if (check_rgp(&j, trim, map_parser, "F \t\n"))
                return (ft_putstr_fd("Error\nWrong RGB colors format\n", 2), 1);
        }
        if (!ft_strncmp(trim, "C ", 2))
        {
            if (check_rgp(&j, trim, map_parser, "C \t\n"))
                return (ft_putstr_fd("Error\nWrong RGB colors format\n", 2), 1);
        }
        free(trim);
	}
    if (j != 2)
        return (ft_putstr_fd("Error\nWrong number of RGB\n", 2), 1);
	else
		return (0);
}
