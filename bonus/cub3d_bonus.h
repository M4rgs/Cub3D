/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gzafer <gzafer@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 01:34:35 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/09 23:47:20 by gzafer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "mlx.h"
# include "src/get_next_line/get_next_line.h"

# include <unistd.h>
# include <stdio.h>
# include <string.h>
# include <fcntl.h>
# include <math.h>
# include <ctype.h>

# define SCREEN_WIDTH 1280
# define SCREEN_HEIGHT 720

# define MINIMAP_SIZE 200
# define MM_PLAYER_SIZE 15
# define MM_WALL_COLOR        0x000000
# define MM_FLOOR_COLOR       0xFFFFFF
# define MM_DOOR_CLOSED_COLOR 0x8B4513
# define MM_DOOR_OPEN_COLOR   0xFFD700
# define MM_PLAYER_COLOR      0xFF0000

# define NORTH 0
# define SOUTH 1
# define WEAST 2
# define EAST 3
# define DOOR 4

# define LEFT_ARROW 65361
# define RIGHT_ARROW 65363
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_E 101
# define KEY_ESC 65307
# define LEFT_SHIFT  65505
# define KEY_SPACE 32

# define PARAM_ERROR "Error\nWrong parametres, try < ./Cub3D map.cub>\n"
# define ERROR_MAP_NOT_FOUND "Error\nMap File not found !\n"
# define EXTANTION_ERROR "Error\nInvalid map extantion '.cub'\n"
# define RGB_ERROR "Error\nWrong RGB colors format\n"
# define TEXTURES_NUMBER_ERROR "Error\nWrong number of textures\n"
# define TEXTURE_FILE_ERROR "Error\nTexture file not found\n"
# define RGB_NUM_ERROR "Error\nWrong number of RGB\n"
# define MAP_CONTENT_ERROR "Error\nInvalid map chars\n"
# define HEAP_ERROR "Error\nHeap Problem\n"
# define PLAYER_ERROR "Error\nPlayer Problem\n"
# define OPEN_WALLS_ERROR "Error\nWalls are open\n"
# define MLX_INIT_ERROR "Error\nMlx initialize faild !\n"
# define MLX_WINDOW_ERROR "Error\nFailed loading window !\n"
# define OPEN_DOORS_ERROR "Error\nInvalid door placement!\n"
# define DOOR_XPM "DO textures/dor.xpm"

typedef struct s_wall
{
	int	startdraw;
	int	enddraw;
	int	height;
}	t_wall;

typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
	int	sh;
	int	e;
}	t_keys;

typedef struct s_player
{
	double	posx;
	double	posy;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	double	move_speed;
	double	rotspeed;
}	t_player;

typedef struct s_ray
{
	double	camerax;
	double	raydirx;
	double	raydiry;
	int		mapx;
	int		mapy;
	double	deltadistx;
	double	deltadisty;
	double	sidedistx;
	double	sidedisty;
	int		stepx;
	int		stepy;
	int		hit;
	int		side;
	double	perpwalldist;
	char	hit_char;
}	t_ray;

typedef struct s_map{
	char	*textures_path[5];
	char	**map_cont;
	int		floor_color[3];
	int		ceiling_color[3];
	int		width;
	int		height;
	char	**map;
	int		player_x;
	int		player_y;
	char	player_orientation;
	int		opened;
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

typedef struct s_anim{
	int	w;
	int	h;
	int	frame;
	int	frame_del;
}	t_anim;

typedef struct s_minimap
{
	int		scale;
	int		offset_x;
	int		offset_y;
}	t_minimap;

typedef struct s_game{
	void		*mlx;
	char		**map;
	char		*d_addr;
	void		*window;
	void		*img;
	int			bits_per_pixel;
	int			size_len;
	int			endian;
	char		*ani_path[5];
	void		*ani_img[5];
	t_anim		*anim;
	int			shooting;
	t_player	player;
	t_text		*texture;
	t_map		*mapc;
	t_keys		keys;
	t_minimap	*minimap;
}	t_game;

typedef struct s_gun
{
	int	w;
	int	h;
	int	bg;
	int	*i_src;
	int	*i_dst;
	int	i;
	int	j;
	int	color;
	int	orig_w;
	int	orig_h;
	int	src_x;
	int	src_y;
}	t_gun;

typedef struct s_texinfo
{
	t_text	*tex;
	double	step;
	double	tex_pos;
	int		tex_x;
	int		tex_num;
}	t_texinfo;

////////HELPER FUCNTIONS////////
int		ft_isspace(const char c);
char	**ft_split(const char *s, char c);
void	ft_putstr_fd(char *s, int fd);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
int		ft_atoi(const char *str);
char	*ft_strdup(const char *s1);
size_t	ft_strlen(const char *s);
char	*ft_substr(char const *s, unsigned int start, size_t len);
int		ft_isdigit(int c);
char	*ft_strtrim(char const *s1, char const *set);
void	*ft_memset(void *b, int c, size_t len);
int		ft_isalpha(int c);
////////HELPER FUCNTIONS////////
int		map_check(t_map *map_parser, char *file);
int		check_rgb(t_map *map_parser);
int		check_map_format(t_map *map_parser);
int		copy_map(t_map *map_parser, int index);
void	get_max_len(t_map *map_parser);
int		is_invalid_map_char(char c);
char	*expand_and_pad(char *src, int width);
int		wall_checker(char **arr, int y, int x);
int		get_start_index(t_map *map_parser, int *start_index);
char	**test_map_create(char **array, int rows);
int		count_file_lines(char *file);
int		is_empty_line(char *line);
int		numlen(int n);
void	free_split(char **split);
void	ft_free_argus(t_map *map_parser);
int		clean_game(t_game *game, int e);
void	raycasting(t_game *game);
void	init_player(t_game *game, char orientation);
int		key_press(int keycode, t_game *game);
int		rgb_to_int(int rgb[3]);
void	my_mlx_pixel_put(t_game *game, int x, int y, int color);
void	init_dda(t_game *game, t_ray *r);
void	initialize_ray(t_game *game, t_ray *r, int x);
void	check_hit(t_game *game, t_ray *r);
void	check_side(t_game *game, t_ray *r);
void	wall_dimensions(t_ray r, int *height, int *startdraw, int *enddraw);
int		put_textures(t_ray *r, t_texinfo *t);
void	init_texture_info(t_game *game, t_ray *r, t_wall *wall, t_texinfo *t);
int		game_loop(t_game *game);
int		key_release(int keycode, t_game *game);
void	move_left(t_game *game);
void	move_right(t_game *game);
void	rotate_left(t_game *game);
void	rotate_right(t_game *game);
int		is_blocking(char c);
void	move_forward(t_game *game);
void	move_backward(t_game *game);
int		mouse_move(int x, int y, t_game *game);
void	interact_with_door(t_game *game);
int		check_doors(char **map);
void	draw_minimap(t_game *game);
void	draw_minimap_player(t_game *game);
int		load_anim(t_game *game);
void	draw_gun(t_game *game);
void	handle_frames(t_game *game);
void	init_minimap(t_game *game);
void	draw_minimap_square(t_game *game, int map_x, int map_y, int color);
void	drawing_check(t_game *game, int x, int y, char c);
void	draw_minimap_player(t_game *game);
void	check_before_put(t_game *game, int x, int y, int color);

#endif