/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olshklya <olshklya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:30:17 by olshklya          #+#    #+#             */
/*   Updated: 2026/12/01 14:30:19 by olshklya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"
#include "../../includes/color.h"

static int	get_wall_color(t_ray *r)
{
	if (r->side == 0 && r->step_x > 0)
		return (WALL_WE);
	if (r->side == 0)
		return (WALL_EA);
	if (r->step_y > 0)
		return (WALL_NO);
	return (WALL_SO);
}

void	draw_column(t_cub *cub, int x)
{
	int	y;
	int	color;

	color = get_wall_color(&cub->ray);
	y = cub->ray.draw_start;
	while (y <= cub->ray.draw_end)
	{
		put_pixel(&cub->img, x, y, color);
		y++;
	}
}

void	draw_background(t_cub *cub)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < WIN_H)
	{
		color = cub->map.ceil_color;
		if (y >= WIN_H / 2)
			color = cub->map.floor_color;
		x = 0;
		while (x < WIN_W)
		{
			put_pixel(&cub->img, x, y, color);
			x++;
		}
		y++;
	}
}