/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olshklya <olshklya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:29:11 by olshklya          #+#    #+#             */
/*   Updated: 2026/12/01 14:29:18 by olshklya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static void	step_ray(t_ray *r)
{
	if (r->side_dist_x < r->side_dist_y)
	{
		r->side_dist_x += r->delta_dist_x;
		r->map_x += r->step_x;
		r->side = 0;
	}
	else
	{
		r->side_dist_y += r->delta_dist_y;
		r->map_y += r->step_y;
		r->side = 1;
	}
}

static int	is_wall(t_cub *cub)
{
	t_ray	*r;

	r = &cub->ray;
	if (r->map_y < 0 || r->map_y >= cub->map.height)
		return (1);
	if (r->map_x < 0 || r->map_x >= cub->map.width)
		return (1);
	return (cub->map.grid[r->map_y][r->map_x] == '1');
}

void	run_dda(t_cub *cub)
{
	while (1)
	{
		step_ray(&cub->ray);
		if (is_wall(cub))
			break ;
	}
}

void	compute_line(t_ray *r)
{
	if (r->side == 0)
		r->perp_dist = r->side_dist_x - r->delta_dist_x;
	else
		r->perp_dist = r->side_dist_y - r->delta_dist_y;
	if (r->perp_dist < 0.0001)
		r->perp_dist = 0.0001;
	r->line_h = (int)(WIN_H / r->perp_dist);
	r->draw_start = -r->line_h / 2 + WIN_H / 2;
	if (r->draw_start < 0)
		r->draw_start = 0;
	r->draw_end = r->line_h / 2 + WIN_H / 2;
	if (r->draw_end >= WIN_H)
		r->draw_end = WIN_H - 1;
}
