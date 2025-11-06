/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_textures.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 08:20:56 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/06 09:29:21 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

static int	get_texture_index(t_ray *r)
{
	if (r->side == 0 && r->raydirx > 0)
		return (EAST);
	else if (r->side == 0 && r->raydirx < 0)
		return (WEAST);
	else if (r->side == 1 && r->raydiry > 0)
		return (SOUTH);
	else
		return (NORTH);
}

void	init_texture_info(t_game *game, t_ray *r, t_wall *wall, t_texinfo *t)
{
	double	wall_x;

	if (r->hit_char == 'D' || r->hit_char == 'd')
    	t->tex_num = DOOR;
	else
		t->tex_num = get_texture_index(r);
	t->tex = &game->texture[t->tex_num];
	if (r->side == 0)
		wall_x = game->player.posy + r->perpwalldist * r->raydiry;
	else
		wall_x = game->player.posx + r->perpwalldist * r->raydirx;
	wall_x -= floor(wall_x);
	t->tex_x = (int)(wall_x * t->tex->width);
	if ((r->side == 0 && r->raydirx > 0)
		|| (r->side == 1 && r->raydiry < 0))
		t->tex_x = t->tex->width - t->tex_x - 1;
	t->step = 1.0 * t->tex->height / wall->height;
	t->tex_pos = (wall->startdraw - SCREEN_HEIGHT / 2
			+ wall->height / 2) * t->step;
}

void	put_textures(t_game *game, t_ray *r, t_texinfo *t, int x, int y)
{
	int		tex_y;
	int		color;

	tex_y = (int)t->tex_pos & (t->tex->height - 1);
	t->tex_pos += t->step;
	color = *(int *)(t->tex->d_addr + (tex_y * t->tex->size_len
				+ t->tex_x * (t->tex->bits_per_pixel / 8)));
	if (r->side == 1)
		color = (color >> 1) & 0x7F7F7F;
	my_mlx_pixel_put(game, x, y, color);
}
