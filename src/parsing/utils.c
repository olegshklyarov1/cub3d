/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mguilber <mguilber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:41:08 by mguilber          #+#    #+#             */
/*   Updated: 2026/12/14 17:41:09 by mguilber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	cpy_map(t_map *map, char *line, int i)
{
	int	n;
	int	len;

	n = 0;
	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		len--;
	map->grid[i] = malloc(sizeof(char) * (map->width + 1));
	if (!map->grid[i])
		return (0);
	ft_memcpy(map->grid[i], line, len);
	while (n + len < map->width)
	{
		map->grid[i][len + n] = ' ';
		n++;
	}
	map->grid[i][len + n] = '\0';
	return (1);
}

char	*clean_n(char *line)
{
	char	*start;

	start = line;
	while (*line != '\n' && *line)
		line++;
	if (*line == '\n')
		*line = '\0';
	return (start);
}

int	check_map_cells(t_cub *cub, char **tgrid)
{
	int	x;
	int	y;

	y = 0;
	while (y < cub->map.height)
	{
		x = 0;
		while (x < cub->map.width)
		{
			if (tgrid[y][x] == '0')
			{
				if (!floodfill(cub->map, tgrid, x, y))
					return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}

int	check_map(t_cub *cub)
{
	char	**tgrid;
	int		valid;

	tgrid = dup_grid(cub->map);
	if (!tgrid)
		return (0);
	valid = check_map_cells(cub, tgrid);
	free_tgrid(tgrid, cub->map.height);
	return (valid);
}
