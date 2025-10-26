/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 01:34:35 by tamounir          #+#    #+#             */
/*   Updated: 2025/10/27 00:10:40 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "libft/libft.h"
# include "mlx/mlx.h"
# include "get_next_line/get_next_line.h"

# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>

# define NORTH 0
# define SOUTH 1
# define WEAST 2
# define EAST 3

typedef struct s_map{
	char	*textures_path[4];
	char	**map_cont;
	int		floor_color[3];
	int		ceiling_color[3];
	int		width;
	char	**map;
	int		player_x;
	int		player_y;
	char	player_orientation;
}	t_map;

typedef struct s_text{
	char	*d_addr;
	void	*img;
	int		width;
	int		height;
	int		bits_per_pixel;
	int		size_len;
	int		endian;
}	t_text;

typedef struct s_game{
	void	*mlx;
	char	**map;
	char	*d_addr;
	void	*window;
	void	*img;
	int		bits_per_pixel;
	int		size_len;
	int		endian;
	t_text	*texture;
	t_map	*mapc;
}	t_game;

int		map_check(t_map *map_parser, char *file);
int		check_rgb(t_map *map_parser);
int		check_map_format(t_map *map_parser);
int		copy_map(t_map *map_parser, int index);
void	get_max_len(t_map *map_parser);
char	*expand_and_pad(char *src, int width);
int		wall_checker(char **arr, int y, int x);
int		get_start_index(t_map *map_parser, int *start_index);
char	**test_map_create(char **array, int rows);
int		count_file_lines(char *file);
void	free_split(char **split);
void	ft_free_argus(t_map *map_parser);
#endif