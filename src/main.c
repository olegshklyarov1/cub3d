/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olshklya <olshklya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 15:43:47 by olshklya          #+#    #+#             */
/*   Updated: 2026/11/02 15:43:59 by olshklya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../includes/cub3d.h"

int main(int argc, char **argv) {
  t_cub cub;
  int ret;

  if (argc != 2)
    return (1);
  init_data(&cub);
  ret = pars_cub(&cub, argv[1]);
  free_map(&cub.map);
  free_tex(&cub);
}
