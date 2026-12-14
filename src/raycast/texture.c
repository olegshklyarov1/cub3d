/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mguilber <mguilber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:44:48 by mguilber          #+#    #+#             */
/*   Updated: 2026/12/14 17:44:49 by mguilber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	get_tex_index(t_ray *r)
{
	if (r->side == 0 && r->step_x > 0)
		return (WE);
	if (r->side == 0)
		return (EA);
	if (r->step_y > 0)
		return (NO);
	return (SO);
}

void	compute_tex_x(t_cub *cub)
{
	t_ray	*r;
	t_tex	*tex;

	r = &cub->ray;
	tex = &cub->tex[get_tex_index(r)];
	if (r->side == 0)
		r->wall_x = cub->player.pos_y + r->perp_dist * r->dir_y;
	else
		r->wall_x = cub->player.pos_x + r->perp_dist * r->dir_x;
	r->wall_x -= floor(r->wall_x);
	r->tex_x = (int)(r->wall_x * tex->width);
	if ((r->side == 0 && r->dir_x < 0) || (r->side == 1 && r->dir_y > 0))
		r->tex_x = tex->width - r->tex_x - 1;
}
