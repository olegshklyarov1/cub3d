/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mguilber <mguilber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:41:05 by mguilber          #+#    #+#             */
/*   Updated: 2026/12/14 17:53:58 by mguilber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	fill_grid(t_map *map, int fd)
{
	char	*line;
	int		i;

	i = 0;
	line = to_map(&fd, NULL);
	while (line && i < map->height)
	{
		if (!cpy_map(map, line, i))
		{
			free(line);
			close(fd);
			return (0);
		}
		free(line);
		line = get_next_line(fd);
		i++;
	}
	free(line);
	close(fd);
	if (i != map->height)
		return (0);
	return (1);
}

t_map	load_map(const char *path)
{
	int		height;
	int		width;
	int		fd;
	t_map	map;

	init_map(&map);
	if (!count_map(path, &height, &width))
		return (map);
	map.height = height;
	map.width = width;
	map.grid = ft_calloc(map.height, sizeof(char *));
	if (!map.grid)
		return (init_map(&map), map);
	fd = open(path, O_RDWR);
	if (fd == -1)
		return (free_map(&map), init_map(&map), map);
	if (!fill_grid(&map, fd))
		return (free_map(&map), init_map(&map), map);
	return (map);
}

static int	check_map_data(t_cub *cub)
{
	if (!cub->map.grid)
		return (write(2, "Error\nCannot load map\n", 22), 0);
	if (!check_chars(cub->map))
		return (write(2, "Error\nInvalid map characters\n", 29), 0);
	if (!find_player(&cub->player, &cub->map))
		return (write(2, "Error\nNo Player Found\n", 22), 0);
	if (!check_map(cub))
		return (write(2, "Error\nNeed closed map\n", 22), 0);
	return (1);
}

static int	check_config(t_cub *cub, char *path)
{
	if (!prcs_conf(cub, path))
		return (write(2, "Error\nNo valid conf\n", 20), 0);
	if (!check_path(*cub))
		return (write(2, "Error\nno valid texture\n", 23), 0);
	return (1);
}

int	pars_cub(t_cub *cub, char *path)
{
	if (!check_extension(path))
		return (write(2, "Error\nMap must have .cub extension\n", 35), 0);
	cub->map = load_map(path);
	if (!check_map_data(cub))
		return (free_all(cub), 0);
	if (!check_config(cub, path))
		return (free_all(cub), 0);
	return (1);
}
