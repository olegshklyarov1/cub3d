/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mguilber <mguilber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:40:53 by mguilber          #+#    #+#             */
/*   Updated: 2026/12/14 17:40:53 by mguilber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	parse_rgb_color(char *line)
{
	int		color;
	char	**rgb;

	if (line[1] != ' ' && line[1] != '\t')
		return (-1);
	line += 1;
	line = skip_wspace(line);
	if (verif_form(line))
		return (-1);
	clean_n(line);
	rgb = ft_split(line, ',');
	if (!rgb)
		return (-1);
	color = conv_color(rgb);
	free_split(rgb);
	if (color == -1)
		return (-1);
	return (color);
}

int	get_rgb(char *line, int *found, t_conf type, t_cub *cub)
{
	int	color;

	if (type < cF)
		return (1);
	if (found[type] == 0)
	{
		color = parse_rgb_color(line);
		if (color == -1)
			return (0);
		if (type == cF)
			cub->map.floor_color = color;
		else
			cub->map.ceil_color = color;
	}
	found[type]++;
	return (1);
}

int	verif_conf(int *found)
{
	int	i;

	i = 0;
	while (i < 6)
	{
		if (found[i] != 1)
			return (1);
		i++;
	}
	return (0);
}

int	find_id(char *start)
{
	if (!ft_strncmp(start, "NO", 2) && (start[2] == ' ' || start[2] == '\t'))
		return (tNO);
	else if (!ft_strncmp(start, "SO", 2) && (start[2] == ' '
			|| start[2] == '\t'))
		return (tSO);
	else if (!ft_strncmp(start, "EA", 2) && (start[2] == ' '
			|| start[2] == '\t'))
		return (tEA);
	else if (!ft_strncmp(start, "WE", 2) && (start[2] == ' '
			|| start[2] == '\t'))
		return (tWE);
	else if (!ft_strncmp(start, "C", 1) && (start[1] == ' '
			|| start[1] == '\t'))
		return (cC);
	else if (!ft_strncmp(start, "F", 1) && (start[1] == ' '
			|| start[1] == '\t'))
		return (cF);
	else
		return (-1);
}

void	clean_fd(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}
