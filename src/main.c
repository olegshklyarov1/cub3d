/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olshklya <olshklya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 15:43:47 by olshklya          #+#    #+#             */
/*   Updated: 2026/12/01 15:05:18 by olshklya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

#include "../includes/cub3d.h"

int	main(int argc, char **argv)
{
	t_cub	cub;

	if (argc != 2)
	{
		ft_putstr_fd("Error\nUsage: ./cub3D map.cub\n", 2);
		return (1);
	}
	init_data(&cub);
	if (!pars_cub(&cub, argv[1]))
		clean_exit(&cub, 1);
	if (init_mlx(&cub))
		clean_exit(&cub, 1);
	if (init_textures(&cub))
		clean_exit(&cub, 1);
	setup_hooks(&cub);
	mlx_loop(cub.mlx);
	return (0);
}
