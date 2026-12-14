/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mguilber <mguilber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:40:56 by mguilber          #+#    #+#             */
/*   Updated: 2026/12/14 17:40:57 by mguilber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	process_line(t_cub *cub, char *start, int *found, int *id)
{
	*id = find_id(start);
	if (*id == -1 || !get_conf(start, found, *id, cub) || !get_rgb(start, found,
			*id, cub))
		return (0);
	return (1);
}

int	parse_lines(t_cub *cub, int fd, int *found, int *id)
{
	char	*line;
	char	*start;

	*id = -1;
	line = get_next_line(fd);
	while (line && !find_map(line))
	{
		start = skip_wspace(line);
		if (*start != '\0' && *start != '\n' && !process_line(cub, start, found,
				id))
		{
			free(line);
			return (0);
		}
		free(line);
		line = get_next_line(fd);
	}
	free(line);
	clean_fd(fd);
	return (1);
}

int	prcs_conf(t_cub *cub, char *path)
{
	int	found[6];
	int	id;
	int	fd;

	ft_bzero(found, sizeof(found));
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (0);
	if (!parse_lines(cub, fd, found, &id))
	{
		close(fd);
		return (0);
	}
	close(fd);
	if (verif_conf(found) || id == -1)
		return (0);
	return (1);
}
