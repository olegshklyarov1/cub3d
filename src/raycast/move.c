/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mguilber <mguilber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 14:38:17 by olshklya          #+#    #+#             */
/*   Updated: 2026/12/14 17:44:40 by mguilber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static int	is_free(t_cub *cub, double x, double y)
{
	int		mx;
	int		my;
	char	c;

	if (x < 0 || y < 0)
		return (0);
	mx = (int)x;
	my = (int)y;
	if (my >= cub->map.height || mx >= cub->map.width)
		return (0);
	c = cub->map.grid[my][mx];
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static void	try_move(t_cub *cub, double dx, double dy)
{
	t_player	*p;
	float		margin_x;
	float		margin_y;

	margin_x = MARGIN;
	margin_y = MARGIN;
	if (dx < 0)
		margin_x = -MARGIN;
	if (dy < 0)
		margin_y = -MARGIN;
	p = &cub->player;
	if (is_free(cub, p->pos_x + dx + margin_x, p->pos_y))
		p->pos_x += dx;
	if (is_free(cub, p->pos_x, p->pos_y + dy + margin_y))
		p->pos_y += dy;
}

static void	rotate(t_player *p, double angle)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = p->dir_x;
	p->dir_x = p->dir_x * cos(angle) - p->dir_y * sin(angle);
	p->dir_y = old_dir_x * sin(angle) + p->dir_y * cos(angle);
	old_plane_x = p->plane_x;
	p->plane_x = p->plane_x * cos(angle) - p->plane_y * sin(angle);
	p->plane_y = old_plane_x * sin(angle) + p->plane_y * cos(angle);
}

void	update_player(t_cub *cub)
{
	t_player	*p;

	p = &cub->player;
	if (p->mov_w)
		try_move(cub, p->dir_x * MOVE_SPEED, p->dir_y * MOVE_SPEED);
	if (p->mov_s)
		try_move(cub, -p->dir_x * MOVE_SPEED, -p->dir_y * MOVE_SPEED);
	if (p->mov_a)
		try_move(cub, p->dir_y * MOVE_SPEED, -p->dir_x * MOVE_SPEED);
	if (p->mov_d)
		try_move(cub, -p->dir_y * MOVE_SPEED, p->dir_x * MOVE_SPEED);
	if (p->rotate_l)
		rotate(p, -ROT_SPEED);
	if (p->rotate_r)
		rotate(p, ROT_SPEED);
}
