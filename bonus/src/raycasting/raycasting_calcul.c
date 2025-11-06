/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_calcul.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 10:09:23 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/06 09:38:28 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

void	init_dda(t_game *game, t_ray *r)
{
	if (!game || !r)
		return ;
	if (r->raydirx < 0)
	{
		r->stepx = -1;
		r->sidedistx = (game->player.posx - r->mapx) * r->deltadistx;
	}
	else
	{
		r->stepx = 1;
		r->sidedistx = (r->mapx + 1.0 - game->player.posx) * r->deltadistx;
	}
	if (r->raydiry < 0)
	{
		r->stepy = -1;
		r->sidedisty = (game->player.posy - r->mapy) * r->deltadisty;
	}
	else
	{
		r->stepy = 1;
		r->sidedisty = (r->mapy + 1.0 - game->player.posy) * r->deltadisty;
	}
}

void	initialize_ray(t_game *game, t_ray *r, int x)
{
	if (!game || !r)
		return ;
	r->camerax = 2 * x / (double)SCREEN_WIDTH - 1;
	r->raydirx = game->player.dir_x + game->player.plane_x * r->camerax;
	r->raydiry = game->player.dir_y + game->player.plane_y * r->camerax;
	r->mapx = (int)game->player.posx;
	r->mapy = (int)game->player.posy;
	if (r->raydirx == 0)
		r->deltadistx = 1e30;
	else
		r->deltadistx = fabs(1 / r->raydirx);
	if (r->raydiry == 0)
		r->deltadisty = 1e30;
	else
		r->deltadisty = fabs(1 / r->raydiry);
	init_dda(game, r);
}

void	check_hit(t_game *game, t_ray *r)
{
	if (!game || !r)
		return ;
	r->hit = 0;
	while (r->hit == 0)
	{
		if (r->sidedistx < r->sidedisty)
		{
			r->sidedistx += r->deltadistx;
			r->mapx += r->stepx;
			r->side = 0;
		}
		else
		{
			r->sidedisty += r->deltadisty;
			r->mapy += r->stepy;
			r->side = 1;
		}
		if (r->mapx < 0 || r->mapx >= game->mapc->width
			|| r->mapy < 0 || r->mapy >= game->mapc->height)
			break ;
		if (game->mapc->map[r->mapy][r->mapx] == '1' \
				|| game->mapc->map[r->mapy][r->mapx] == 'D')
			{
				r->hit = 1;
				r->hit_char = game->mapc->map[r->mapy][r->mapx];

			}
	}
}

void	check_side(t_game *game, t_ray *r)
{
	if (!game || !r)
		return ;
	if (r->side == 0)
		r->perpwalldist = (r->sidedistx - r->deltadistx);
	else
		r->perpwalldist = (r->sidedisty - r->deltadisty);
	if (r->perpwalldist < 0.0001)
		r->perpwalldist = 0.0001;
}

void	wall_dimensions(t_ray r, int *height, int *startdraw, int *enddraw)
{
	*height = (int)(SCREEN_HEIGHT / r.perpwalldist);
	*startdraw = -*height / 2 + SCREEN_HEIGHT / 2;
	if (*startdraw < 0)
		*startdraw = 0;
	*enddraw = *height / 2 + SCREEN_HEIGHT / 2;
	if (*enddraw >= SCREEN_HEIGHT)
		*enddraw = SCREEN_HEIGHT - 1;
}
