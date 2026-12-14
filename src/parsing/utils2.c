/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mguilber <mguilber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:41:11 by mguilber          #+#    #+#             */
/*   Updated: 2026/12/14 17:41:12 by mguilber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	free_all(t_cub *cub)
{
	free_map(&cub->map);
	free_textures(cub);
}

void	free_split(char **split)
{
	int	i;

	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

void	set_dir(t_player *p, char c)
{
	p->dir_x = 0.0;
	p->dir_y = 0.0;
	if (c == 'N')
		p->dir_y = -1.0;
	else if (c == 'S')
		p->dir_y = 1.0;
	else if (c == 'E')
		p->dir_x = 1.0;
	else if (c == 'W')
		p->dir_x = -1.0;
	p->plane_x = -p->dir_y * 0.66;
	p->plane_y = p->dir_x * 0.66;
}

void	save_player(t_map *map, t_player *player, int x, int y)
{
	player->pos_x = x + 0.5;
	player->pos_y = y + 0.5;
	set_dir(player, map->grid[y][x]);
	map->grid[y][x] = '0';
}

int	find_player(t_player *player, t_map *map)
{
	int	y;
	int	x;
	int	verif;

	verif = 0;
	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->width)
		{
			if (map->grid[y][x] == 'N' || map->grid[y][x] == 'W' ||
				map->grid[y][x] == 'E' || map->grid[y][x] == 'S')
			{
				save_player(map, player, x, y);
				verif++;
			}
			x++;
		}
		y++;
	}
	if (verif != 1)
		return (0);
	return (1);
}
