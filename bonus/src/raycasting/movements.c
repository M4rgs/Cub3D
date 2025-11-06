
#include "../../cub3d_bonus.h"

int is_blocking(char c, t_game *game)
{
	return  (c == 'D' || c == '1');
}

void	move_left(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx - game->player.dir_y * game->player.move_speed;
	new_y = game->player.posy + game->player.dir_x * game->player.move_speed;
	if (!is_blocking(game->map[(int)game->player.posy][(int)(new_x - game->player.dir_y * 0.4)], game))
    	game->player.posx = new_x;

	if (!is_blocking(game->map[(int)(new_y + game->player.dir_x * 0.4)][(int)game->player.posx], game))
    	game->player.posy = new_y;

}

void	move_right(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx + game->player.dir_y * game->player.move_speed;
	new_y = game->player.posy - game->player.dir_x * game->player.move_speed;
	if (!is_blocking(game->map[(int)(game->player.posy)][(int)(new_x + game->player.dir_y * 0.4)], game))
    	game->player.posx = new_x;

	if (!is_blocking(game->map[(int)(new_y - game->player.dir_x * 0.4)][(int)(game->player.posx)], game))
    	game->player.posy = new_y;

}

void	rotate_left(t_game *game)
{
	double	old_dir_x;
	double	old_plane_x;

	if (!game)
		return ;
	old_dir_x = game->player.dir_x;
	old_plane_x = game->player.plane_x;
	game->player.dir_x = game->player.dir_x * cos(game->player.rotspeed) - \
		game->player.dir_y * sin(game->player.rotspeed);
	game->player.dir_y = old_dir_x * sin(game->player.rotspeed) + \
		game->player.dir_y * cos(game->player.rotspeed);
	game->player.plane_x = game->player.plane_x * cos(game->player.rotspeed) - \
		game->player.plane_y * sin(game->player.rotspeed);
	game->player.plane_y = old_plane_x * sin(game->player.rotspeed) + \
		game->player.plane_y * cos(game->player.rotspeed);
}

void	rotate_right(t_game *game)
{
	double	old_dir_x;
	double	oldplane_x;

	if (!game)
		return ;
	old_dir_x = game->player.dir_x;
	oldplane_x = game->player.plane_x;
	game->player.dir_x = game->player.dir_x * cos(-game->player.rotspeed) - \
		game->player.dir_y * sin(-game->player.rotspeed);
	game->player.dir_y = old_dir_x * sin(-game->player.rotspeed) + \
		game->player.dir_y * cos(-game->player.rotspeed);
	game->player.plane_x = game->player.plane_x * cos(-game->player.rotspeed) - \
		game->player.plane_y * sin(-game->player.rotspeed);
	game->player.plane_y = oldplane_x * sin(-game->player.rotspeed) + \
		game->player.plane_y * cos(-game->player.rotspeed);
}

void	move_forward(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx + game->player.dir_x * game->player.move_speed;
	new_y = game->player.posy + game->player.dir_y * game->player.move_speed;
	if (!is_blocking(game->map[(int)(game->player.posy)][(int)(new_x + \
			game->player.dir_x * 0.4)], game))
		game->player.posx = new_x;
	if (!is_blocking(game->map[(int)(new_y + game->player.dir_y * \
			0.4)][(int)(game->player.posx)], game))
		game->player.posy = new_y;
}

void	move_backward(t_game *game)
{
	double	new_x;
	double	new_y;

	if (!game || !game->mapc || !game->mapc->map)
		return ;
	new_x = game->player.posx - game->player.dir_x * game->player.move_speed;
	new_y = game->player.posy - game->player.dir_y * game->player.move_speed;
	if (!is_blocking(game->map[(int)(game->player.posy)][(int)(new_x - game->player.dir_x * 0.4)], game))
		game->player.posx = new_x;
	if (!is_blocking(game->map[(int)(new_y - game->player.dir_y * 0.4)][(int)(game->player.posx)], game))
		game->player.posy = new_y;
}
