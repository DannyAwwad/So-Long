/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:23:35 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:23:35 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	refresh_map(t_game *game, char *map_name)
{
	free_map(game);
	create_map_grid(game, map_name);
}

int	valid_path(t_game *game, int x, int y, char c)
{
	int	up;
	int	down;
	int	left;
	int	right;

	if (game->map[y][x] == '1' || (game->map[y][x] == 'E' && c == 'P'))
		return (0);
	if (game->map[y][x] == c)
		return (1);
	game->map[y][x] = '1';
	up = valid_path(game, x, y - 1, c);
	down = valid_path(game, x, y + 1, c);
	right = valid_path(game, x + 1, y, c);
	left = valid_path(game, x - 1, y, c);
	return (up || down || left || right);
}

int	check_paths(t_game *game, char *map_name)
{
	int	i;
	int	j;

	i = -1;
	while (++i < game->height)
	{
		j = -1;
		while (++j < game->width)
		{
			if (game->map[i][j] == 'P')
			{
				if (!valid_path(game, j, i, 'E'))
					return (ft_putstr("Error\nUnreachable exit\n"), 0);
				refresh_map(game, map_name);
			}
			if (game->map[i][j] == 'C')
			{
				if (!valid_path(game, j, i, 'P'))
					return (ft_putstr("Error\nUnreachable collectible\n"), 0);
				refresh_map(game, map_name);
			}
		}
	}
	refresh_map(game, map_name);
	return (1);
}

int	check_shape(t_game *game)
{
	if (game->height == game->width)
		return (ft_putstr("Error\nMap must be recangular\n"), 0);
	else
		return (1);
}
