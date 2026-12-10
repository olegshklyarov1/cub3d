/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olshklya <olshklya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:30:17 by olshklya          #+#    #+#             */
/*   Updated: 2026/12/09 14:29:49 by olshklya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static int	get_tex_color(t_tex *tex, int x, int y)
{
	char	*src;

	if (x < 0)
		x = 0;
	if (x >= tex->width)
		x = tex->width - 1;
	if (y < 0)
		y = 0;
	if (y >= tex->height)
		y = tex->height - 1;
	src = tex->img.addr + y * tex->img.line_len + x * (tex->img.bpp / 8);
	return (*(unsigned int *)src);
}

void	draw_column(t_cub *cub, int x)
{
	t_ray	*r;
	t_tex	*tex;
	double	step;
	double	tex_pos;
	int		y;

	r = &cub->ray;
	tex = &cub->tex[get_tex_index(r)];
	step = (double)tex->height / r->line_h;
	tex_pos = (r->draw_start - WIN_H / 2 + r->line_h / 2) * step;
	y = r->draw_start;
	while (y <= r->draw_end)
	{
		put_pixel(&cub->img, x, y, get_tex_color(tex, r->tex_x, (int)tex_pos));
		tex_pos += step;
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
