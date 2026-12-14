/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mguilber <mguilber@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:40:49 by mguilber          #+#    #+#             */
/*   Updated: 2026/12/14 17:40:49 by mguilber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

char	*skip_wspace(char *str)
{
	while (*str == ' ' || *str == '\t')
		str++;
	return (str);
}

int	get_conf(char *line, int *found, t_conf type, t_cub *cub)
{
	if (type <= tWE)
	{
		if (found[type] == 0)
		{
			if (line[2] != ' ' && line[2] != '\t')
				return (0);
			line += 2;
			line = skip_wspace(line);
			if (*line == '\0' || *line == '\n')
				return (0);
			cub->tex[type].path = ft_strdup(line);
			if (!cub->tex[type].path)
				return (0);
			clean_n(cub->tex[type].path);
		}
		found[type]++;
	}
	return (1);
}

int	verif_form(char *line)
{
	int	nb;
	int	verif;

	nb = 0;
	verif = 0;
	while (*line && *line != '\n')
	{
		if (*line >= '0' && *line <= '9')
			nb++;
		else if (*line == ',' && nb > 0 && verif < 2)
		{
			nb = 0;
			verif++;
		}
		else
			return (1);
		line++;
	}
	if (verif != 2 || nb == 0)
		return (1);
	return (0);
}

int	verif_color(char **rgb, int *color)
{
	int	i;

	i = 0;
	while (rgb[*color])
	{
		while (rgb[*color][i])
		{
			if (i > 2 || !ft_isdigit(rgb[*color][i]))
				return (-1);
			i++;
		}
		if (i == 0)
			return (-1);
		i = 0;
		(*color)++;
	}
	return (1);
}

int	conv_color(char **rgb)
{
	int	r;
	int	g;
	int	b;
	int	color;

	color = 0;
	if (verif_color(rgb, &color) == -1)
		return (-1);
	if (color != 3)
		return (-1);
	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		return (-1);
	color = (r << 16) | (g << 8) | b;
	return (color);
}
