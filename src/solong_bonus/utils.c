/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:25:03 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:25:03 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

int	iselement(char c)
{
	char	*el;
	int		i;

	i = -1;
	el = "01PCET";
	while (++i < ft_strlen(el))
		if (c == el[i])
			return (1);
	return (0);
}

void	free_textures(t_game *game)
{
	if (game->wall.img)
		mlx_destroy_image(game->mlx, game->wall.img);
	if (game->collectible.img)
		mlx_destroy_image(game->mlx, game->collectible.img);
	if (game->exit.img)
		mlx_destroy_image(game->mlx, game->exit.img);
	if (game->player.img)
		mlx_destroy_image(game->mlx, game->player.img);
	if (game->floor.img)
		mlx_destroy_image(game->mlx, game->floor.img);
	if (game->enemy.img)
		mlx_destroy_image(game->mlx, game->enemy.img);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}

void	free_resources(t_game *game)
{
	int	i;

	i = -1;
	if (game->map)
	{
		while (++i < game->height)
			free(game->map[i]);
		free(game->map);
	}
	free_textures(game);
	if (game->enemies)
		free_enemy(game);
}

void	free_map(t_game *game)
{
	int	i;

	i = -1;
	while (++i < game->height)
		free(game->map[i]);
	free(game->map);
}

void	ragequit(char *message, t_game *game)
{
	ft_putstr(message);
	if (game)
		close_game(game);
	exit(EXIT_FAILURE);
}
