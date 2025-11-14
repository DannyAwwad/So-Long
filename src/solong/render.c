/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:23:09 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:23:09 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	xpm_to_image(t_game *game)
{
	game->wall.img = mlx_xpm_file_to_image(game->mlx,
			"xpm/wall.xpm", &game->wall.width, &game->wall.height);
	game->collectible.img = mlx_xpm_file_to_image(game->mlx,
			"xpm/collectible.xpm", &game->collectible.width,
			&game->collectible.height);
	game->exit.img = mlx_xpm_file_to_image(game->mlx, "xpm/exit.xpm",
			&game->exit.width, &game->exit.height);
	game->player.img = mlx_xpm_file_to_image(game->mlx,
			"xpm/player.xpm", &game->player.width, &game->player.height);
	game->floor.img = mlx_xpm_file_to_image(game->mlx,
			"xpm/floor.xpm", &game->floor.width, &game->floor.height);
	if (!game->wall.img || !game->collectible.img || !game->exit.img
		|| !game->player.img || !game->floor.img)
	{
		free_resources(game);
		ragequit("Error\nError loading textures");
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
}

int	render_map(t_game *game)
{
	int	i;
	int	j;

	i = -1;
	while (++i < game->height)
	{
		j = -1;
		while (++j < game->width)
			images_to_window(game, i, j);
	}
	return (0);
}
