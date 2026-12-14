/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mguilber <mguilber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:41:01 by mguilber          #+#    #+#             */
/*   Updated: 2026/12/14 17:46:38 by mguilber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	check_path(t_cub cub)
{
	int	i;
	int	fd;

	i = 0;
	while (i < 4)
	{
		fd = open(cub.tex[i].path, O_RDONLY);
		if (fd == -1)
		{
			return (0);
		}
		close(fd);
		i++;
	}
	return (1);
}

int	find_map(char *line)
{
	int	i;
	int	valid;

	i = 0;
	valid = 0;
	while (line[i])
	{
		if (line[i] == '0' || line[i] == '1' || line[i] == 'N' || line[i] == 'S'
			|| line[i] == 'E' || line[i] == 'W')
			valid = 1;
		else if (line[i] != ' ' && line[i] != '\n')
			return (0);
		i++;
	}
	return (valid);
}

char	*to_map(int *fd, const char *path)
{
	char	*line;

	if (path != NULL)
	{
		*fd = open(path, O_RDONLY);
		if (*fd == -1)
			return (0);
	}
	line = get_next_line(*fd);
	while (line && !find_map(line))
	{
		free(line);
		line = get_next_line(*fd);
	}
	return (line);
}

int	count_map(const char *path, int *height, int *width)
{
	char	*line;
	int		fd;
	int		len;

	*height = 0;
	*width = 0;
	line = to_map(&fd, path);
	while (line)
	{
		len = ft_strlen(line);
		if (len > 0 && line[len - 1] == '\n')
			len--;
		if (len > *width)
			*width = len;
		(*height)++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (1);
}

void	free_map(t_map *map)
{
	int	y;

	if (!map || !map->grid)
		return ;
	y = 0;
	while (y < map->height)
	{
		free(map->grid[y]);
		y++;
	}
	free(map->grid);
	map->grid = NULL;
	map->height = 0;
	map->width = 0;
}
