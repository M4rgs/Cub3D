/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gzafer <gzafer@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 01:54:08 by gzafer            #+#    #+#             */
/*   Updated: 2025/10/23 06:03:10 by gzafer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void init_player(t_game *game, char orientation)
{
    game->player.posx = game->mapc->player_x + 0.5;
    game->player.posy = game->mapc->player_y + 0.5;
    if (orientation == 'N')
    {
        game->player.dir_x = 0;
        game->player.dir_y = -1;
        game->player.plane_x = 0.66;
        game->player.plane_y = 0;
    }
    else if (orientation == 'S')
    {
        game->player.dir_x = 0;
        game->player.dir_y = 1;
        game->player.plane_x = -0.66;
        game->player.plane_y = 0;
    }
    else if (orientation == 'E')
    {
        game->player.dir_x = 1;
        game->player.dir_y = 0;
        game->player.plane_x = 0;
        game->player.plane_y = 0.66;
    }
    else if (orientation == 'W')
    {
        game->player.dir_x = -1;
        game->player.dir_y = 0;
        game->player.plane_x = 0;
        game->player.plane_y = -0.66;
    }
}

void    initialize_ray(t_game *game, t_ray *r, int x)
{
        r->cameraX = 2 * x / (double)SCREEN_WIDTH - 1;
        r->rayDirX = game->player.dir_x + game->player.plane_x * r->cameraX;
        r->rayDirY = game->player.dir_y + game->player.plane_y * r->cameraX;
        r->mapX = (int)game->player.posx;
        r->mapY = (int)game->player.posy;
        if (r->rayDirX == 0)
            r->deltaDistX = 1e30;
        else
            r->deltaDistX = fabs(1 / r->rayDirX);

        if (r->rayDirY == 0)
            r->deltaDistY = 1e30;
        else
            r->deltaDistY = fabs(1 / r->rayDirY);
        if (r->rayDirX < 0)
        {
            r->stepX = -1;
            r->sideDistX = (game->player.posx - r->mapX) * r->deltaDistX;
        }
        else
        {
            r->stepX = 1;
            r->sideDistX = (r->mapX + 1.0 - game->player.posx) * r->deltaDistX;
        }
        if (r->rayDirY < 0)
        {
            r->stepY = -1;
            r->sideDistY = (game->player.posy - r->mapY) * r->deltaDistY;
        }
        else
        {
            r->stepY = 1;
            r->sideDistY = (r->mapY + 1.0 - game->player.posy) * r->deltaDistY;
        }
}

void    raycasting(t_game *game)
{
    int x;
    t_ray r;

    x = 0;
    while (x < SCREEN_WIDTH)
    {
        initialize_ray(game, &r, x);
        r.hit = 0;
        while (r.hit == 0)
        {
            if (r.sideDistX < r.sideDistY)
            {
                r.sideDistX += r.deltaDistX;
                r.mapX += r.stepX;
                r.side = 0;
            }
            else
            {
                r.sideDistY += r.deltaDistY;
               r.mapY += r.stepY;
                r.side = 1;
            }
            if (game->mapc->map[r.mapY][r.mapX] == '1')
                r.hit = 1;
        }
        if (r.side == 0)
            r.perpWallDist = (r.sideDistX - r.deltaDistX);
        else
            r.perpWallDist = (r.sideDistY - r.deltaDistY);
        x++;
    }
}
