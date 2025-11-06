/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 02:47:53 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/06 09:29:21 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

int	check_saved_textures(int textures_num, t_map *map_parser)
{
	int	fd;
	int	i;

	i = -1;
	while (++i < 4)
	{
		if (!map_parser->textures_path[i] || textures_num != 4)
			return (ft_putstr_fd(TEXTURES_NUMBER_ERROR, 2), 1);
	}
	i = -1;
	while (++i < 4)
	{
		fd = open(map_parser->textures_path[i], O_RDONLY);
		if (fd == -1)
			return (ft_putstr_fd(TEXTURE_FILE_ERROR, 2), 1);
		close(fd);
	}
	return (0);
}

void	save_texture(char **dest, char *line, const char *cont)
{
	char	*tmp;

	if (ft_strncmp(line, cont, 3) == 0 && !*dest)
	{
		tmp = ft_substr(line, 3, ft_strlen(line) - 3);
		*dest = ft_strtrim(tmp, " \t\n");
		free(tmp);
	}
}

int	check_textures(t_map *map_parser)
{
	int		i;
	int		j;
	char	*trim;

	i = -1;
	j = 0;
	while (map_parser->map_cont && map_parser->map_cont[++i])
	{
		trim = ft_strtrim(map_parser->map_cont[i], " \t");
		if (!ft_strncmp(trim, "NO ", 3) || !ft_strncmp(trim, "SO ", 3)
			|| !ft_strncmp(trim, "WE ", 3) || !ft_strncmp(trim, "EA ", 3))
			j++;
		save_texture(&map_parser->textures_path[NORTH], trim, "NO ");
		save_texture(&map_parser->textures_path[SOUTH], trim, "SO ");
		save_texture(&map_parser->textures_path[WEAST], trim, "WE ");
		save_texture(&map_parser->textures_path[EAST], trim, "EA ");
		free(trim);
	}
	save_texture(&map_parser->textures_path[DOOR], "DO textures/dor.xpm", "DO ");
	if (check_saved_textures(j, map_parser))
		return (1);
	return (0);
}

static int	load_lines(t_map *map_parser, char *file, int nlines)
{
	int		fd;
	int		i;
	char	*line;
	char	*trim;

	(void)nlines;
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (1);
	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		trim = ft_strtrim(line, "\n");
		map_parser->map_cont[i++] = ft_strdup(trim);
		free(line);
		free(trim);
		line = get_next_line(fd);
	}
	map_parser->map_cont[i] = NULL;
	close(fd);
	return (0);
}

int	map_check(t_map *map_parser, char *file)
{
	int	nlines;

	nlines = count_file_lines(file);
	if (nlines < 0)
		return (1);
	map_parser->map_cont = malloc(sizeof(char *) * (nlines + 1));
	if (!map_parser->map_cont)
		return (1);
	if (load_lines(map_parser, file, nlines))
		return (1);
	if (check_textures(map_parser))
		return (1);
	if (check_rgb(map_parser))
		return (1);
	if (check_map_format(map_parser))
		return (1);
	return (0);
}
