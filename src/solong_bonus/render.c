/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:24:39 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:24:39 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	xpm_to_image(t_game *game)
{
	game->wall.img = mlx_xpm_file_to_image(game->mlx,
			"xpm_bonus/wall.xpm", &game->wall.width, &game->wall.height);
	game->collectible.img = mlx_xpm_file_to_image(game->mlx,
			"xpm_bonus/C1.xpm", &game->collectible.width,
			&game->collectible.height);
	game->exit.img = mlx_xpm_file_to_image(game->mlx, "xpm/exit.xpm",
			&game->exit.width, &game->exit.height);
	game->player.img = mlx_xpm_file_to_image(game->mlx,
			"xpm_bonus/PI1.xpm", &game->player.width, &game->player.height);
	game->floor.img = mlx_xpm_file_to_image(game->mlx,
			"xpm_bonus/floor.xpm", &game->floor.width, &game->floor.height);
	game->enemy.img = mlx_xpm_file_to_image(game->mlx,
			"xpm_bonus/E1.xpm", &game->enemy.width, &game->enemy.height);
	if (!game->wall.img || !game->collectible.img || !game->exit.img
		|| !game->player.img || !game->floor.img || !game->enemy.img)
	{
		free_resources(game);
		ragequit("Error\nError loading textures", game);
	}
}

void	images_to_window(t_game *game, int y, int x)
{
	if (game->map[y][x] == '1')
		mlx_put_image_to_window(game->mlx, game->win,
			game->wall.img, x * RES, y * RES);
	if (game->map[y][x] == '0')
		mlx_put_image_to_window(game->mlx, game->win,
			game->floor.img, x * RES, y * RES);
	if (game->map[y][x] == 'P')
		mlx_put_image_to_window(game->mlx, game->win,
			game->player.img, x * RES, y * RES);
	if (game->map[y][x] == 'C')
		mlx_put_image_to_window(game->mlx, game->win,
			game->collectible.img, x * RES, y * RES);
	if (game->map[y][x] == 'E')
		mlx_put_image_to_window(game->mlx, game->win,
			game->exit.img, x * RES, y * RES);
	if (game->map[y][x] == 'T')
		mlx_put_image_to_window(game->mlx, game->win,
			game->enemy.img, x * RES, y * RES);
}

int	render_map(t_game *game)
{
	int		i;
	int		j;
	char	*moves_str;

	i = -1;
	while (++i < game->height)
	{
		j = -1;
		while (++j < game->width)
			images_to_window(game, i, j);
	}
	mlx_string_put(game->mlx, game->win, 25, 25, 0xFFFFFF, "Moves: ");
	moves_str = ft_itoa(game->moves);
	mlx_string_put(game->mlx, game->win, 65, 25, 0xFFFFFF, moves_str);
	free(moves_str);
	return (0);
}
