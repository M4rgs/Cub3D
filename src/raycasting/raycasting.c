/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gzafer <gzafer@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 01:54:08 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/01 11:33:51 by gzafer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int init_player2(t_game *game, char orientation)
{
    if (!game)
        return (0);
    if (orientation == 'E')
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
    else
    {
        game->player.dir_x = 0;
        game->player.dir_y = 1;
        game->player.plane_x = -0.66;
        game->player.plane_y = 0;
        return (0);
    }
    return 1;
}

int init_player(t_game *game, char orientation)
{
    if (!game || !game->mapc)
        return 0;
    game->player.posx = game->mapc->player_x + 0.5;
    game->player.posy = game->mapc->player_y + 0.5;
    game->player.move_speed = 0.1;
    game->player.rot_speed = 0.05;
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
    else if (!init_player2(game, orientation))
    {
        printf("Warning: player orientation not recognized, using default S\n");
    }
    return (1);
}


void    init_dda(t_game *game, t_ray *r)
{
    if (!game || !r)
        return ;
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


void    initialize_ray(t_game *game, t_ray *r, int x)
{
    if (!game || !r)
        return ;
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
    init_dda(game, r);
}

void    check_hit(t_game *game, t_ray *r)
{
    if (!game || !r)
        return ;
    r->hit = 0;
    while (r->hit == 0)
    {
        if (r->sideDistX < r->sideDistY)
        {
            r->sideDistX += r->deltaDistX;
            r->mapX += r->stepX;
            r->side = 0;
        }
        else
        {
            r->sideDistY += r->deltaDistY;
            r->mapY += r->stepY;
            r->side = 1;
        }
        if (r->mapY < 0 || r->mapX < 0 || r->mapY >= game->mapc->width || r->mapX >= game->mapc->width)
            break;
        if (game->mapc->map[r->mapY][r->mapX] == '1')
            r->hit = 1;
    }
}

void    check_side(t_game *game, t_ray *r)
{
    if (!game || !r)
        return ;
    if (r->side == 0)
        r->perpWallDist = (r->sideDistX - r->deltaDistX);
    else
        r->perpWallDist = (r->sideDistY - r->deltaDistY);
    if (r->perpWallDist < 0.0001)
        r->perpWallDist = 0.0001;
}

void    wall_dimensions(t_ray r, int *height, int *startdraw, int *enddraw)
{
    *height = (int)(SCREEN_HEIGHT / r.perpWallDist);
    *startdraw = -*height / 2 + SCREEN_HEIGHT / 2;
    if (*startdraw < 0)
        *startdraw = 0;
    *enddraw = *height / 2 + SCREEN_HEIGHT / 2;
    if (*enddraw >= SCREEN_HEIGHT)
        *enddraw = SCREEN_HEIGHT - 1;
}

int	rgb_to_int(int rgb[3])
{
    if (!rgb)
        return (0x000000);
    return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}

void    my_mlx_pixel_put(t_game *game, int x, int y, int color)
{
    char    *dst;

    dst = game->d_addr + (y * game->size_len + x * (game->bits_per_pixel / 8));
    *(unsigned int *)dst = color;
}

void    wall_drawing(t_game *game, t_ray r, int x, int startdraw, int enddraw)
{
    int y;
    int ceiling_color;
    int floor_color;
    int wall_color;

    ceiling_color = rgb_to_int(game->mapc->ceiling_color);
    floor_color = rgb_to_int(game->mapc->floor_color);
    if (r.side == 1)
        wall_color = 0x3399FF;
    else
        wall_color = 0x0033CC;
    y = 0;
    while (y < SCREEN_HEIGHT)
    {
        if (y < startdraw)
            my_mlx_pixel_put(game, x, y, ceiling_color);
        else if (y < enddraw)
            my_mlx_pixel_put(game, x, y, wall_color);
        else
            my_mlx_pixel_put(game, x, y, floor_color);
        y++;
    }
}

void    raycasting(t_game *game)
{
    int x;
    t_ray r;
    int height;
    int startdraw;
    int enddraw;

    if (!game)
        return ;
    x = 0;
    while (x < SCREEN_WIDTH)
    {
        initialize_ray(game, &r, x);
        check_hit(game, &r);
        check_side(game, &r);
        wall_dimensions(r, &height, &startdraw, &enddraw);
        wall_drawing(game, r, x, startdraw, enddraw);
        x++;
    }
    mlx_put_image_to_window(game->mlx, game->window, game->img, 0, 0);
}

