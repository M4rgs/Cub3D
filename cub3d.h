/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 01:34:35 by tamounir          #+#    #+#             */
/*   Updated: 2025/09/26 05:22:03 by tamounir         ###   ########.fr       */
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

typedef struct s_game{
	void	*mlx;
	char	**map;
	void	*window;
}	t_game;

typedef struct s_map{
	char	*textures_path[4];
	char	**map_cont;
	int		floor_color[3];
	int		ceiling_color[3];
}	t_map;





int	map_check(t_map *map_parser, char *file);
int check_rgb(t_map *map_parser);

#endif