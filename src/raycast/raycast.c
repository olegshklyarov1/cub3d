/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olshklya <olshklya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:26:53 by olshklya          #+#    #+#             */
/*   Updated: 2026/12/09 14:38:53 by olshklya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

#include "../../includes/cub3d.h"

static void	init_ray(t_cub *cub, int x)
{
	t_ray		*r;
	t_player	*p;

	r = &cub->ray;
	p = &cub->player;
	r->camera_x = 2.0 * x / WIN_W - 1.0;
	r->dir_x = p->dir_x + p->plane_x * r->camera_x;
	r->dir_y = p->dir_y + p->plane_y * r->camera_x;
	r->map_x = (int)p->pos_x;
	r->map_y = (int)p->pos_y;
	r->delta_dist_x = 1e30;
	r->delta_dist_y = 1e30;
	if (r->dir_x != 0.0)
		r->delta_dist_x = fabs(1.0 / r->dir_x);
	if (r->dir_y != 0.0)
		r->delta_dist_y = fabs(1.0 / r->dir_y);
}

static void	init_step_x(t_ray *r, t_player *p)
{
	if (r->dir_x < 0)
	{
		r->step_x = -1;
		r->side_dist_x = (p->pos_x - r->map_x) * r->delta_dist_x;
	}
	else
	{
		r->step_x = 1;
		r->side_dist_x = (r->map_x + 1.0 - p->pos_x) * r->delta_dist_x;
	}
}

static void	init_step_y(t_ray *r, t_player *p)
{
	if (r->dir_y < 0)
	{
		r->step_y = -1;
		r->side_dist_y = (p->pos_y - r->map_y) * r->delta_dist_y;
	}
	else
	{
		r->step_y = 1;
		r->side_dist_y = (r->map_y + 1.0 - p->pos_y) * r->delta_dist_y;
	}
}

void	raycast(t_cub *cub)
{
	int	x;

	x = 0;
	while (x < WIN_W)
	{
		init_ray(cub, x);
		init_step_x(&cub->ray, &cub->player);
		init_step_y(&cub->ray, &cub->player);
		run_dda(cub);
		compute_line(&cub->ray);
		compute_tex_x(cub);
		draw_column(cub, x);
		x++;
	}
}
