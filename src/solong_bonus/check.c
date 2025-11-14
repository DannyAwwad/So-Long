/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:23:31 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:23:31 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

int	check_borders(t_game *game)
{
	int	i;

	i = -1;
	while (++i < game->width)
		if (game->map[0][i] != '1' || game->map[game->height - 1][i] != '1')
			return (ft_putstr("Error\nInvalid borders\n"), 0);
	i = -1;
	while (++i < game->height)
		if (game->map[i][0] != '1' || game->map[i][game->width - 1] != '1')
			return (ft_putstr("Error\nInvalid borders\n"), 0);
	return (1);
}

int	check_element_count(t_game *game)
{
	int	i;
	int	j;
	int	inter[3];

	inter[0] = 0;
	inter[1] = 0;
	inter[2] = 0;
	i = -1;
	while (++i < game->height)
	{
		j = -1;
		while (++j < game->width)
		{
			if ((game->map[i][j]) == 'P')
				inter[0]++;
			if ((game->map[i][j]) == 'C')
				inter[1]++;
			if ((game->map[i][j]) == 'E')
				inter[2]++;
		}
	}
	if (inter[0] != 1 || inter[1] < 1 || inter[2] != 1)
		return (ft_putstr("Error\nInvalid elements count\n"), 0);
	return (1);
}

int	check_elements(t_game *game)
{
	int	i;
	int	j;

	i = -1;
	while (++i < game->height)
	{
		j = -1;
		while (++j < game->width)
			if (!iselement(game->map[i][j]))
				return (ft_putstr("Error\nInvalid elements\n"), 0);
	}
	return (1);
}

int	check_map_extention(char *argv2)
{
	int	len;

	len = ft_strlen(argv2);
	if (len < 4)
		return (ft_putstr("Error\nInvalid map name or extension\n"), 0);
	if (argv2[len - 1] != 'r' || argv2[len - 2] != 'e'
		|| argv2[len - 3] != 'b' || argv2[len - 4] != '.')
		return (ft_putstr("Error\nInvalid map extention (map.ber)\n"), 0);
	return (1);
}
