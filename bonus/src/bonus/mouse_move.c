/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_move.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 13:44:15 by gzafer            #+#    #+#             */
/*   Updated: 2025/11/07 09:29:01 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

int	mouse_move(int x, int y, t_game *game)
{
	static int	prev_x = -1;

	(void)y;
	if (prev_x == -1)
		prev_x = x;
	else if (x > prev_x)
		rotate_left(game);
	else if (x < prev_x)
		rotate_right(game);
	prev_x = x;
	return (0);
}
