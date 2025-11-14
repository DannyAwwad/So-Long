/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:25:06 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:25:06 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

int	col_count(t_game *game)
{
	int	i;
	int	j;

	i = -1;
	game->collectibles = 0;
	while (++i < game->height)
	{
		j = -1;
		while (++j < game->width)
			if (game->map[i][j] == 'C')
				game->collectibles++;
	}
	return (game->collectibles);
}

void	player_pos(t_game *game)
{
	int	i;
	int	j;

	i = -1;
	game->collectibles = 0;
	while (++i < game->height)
	{
		j = -1;
		while (++j < game->width)
		{
			if (game->map[i][j] == 'P')
			{
				game->player_x = j;
				game->player_y = i;
			}
		}
	}
}

int	close_game(t_game *game)
{
	if (game)
		free_resources(game);
	exit(EXIT_SUCCESS);
	return (0);
}

void	move(t_game *game, int nx, int ny)
{
	if (game->map[ny][nx] == 'T')
		you_lost(game);
	if (game->map[ny][nx] != '1')
	{
		if (game->map[ny][nx] == 'E' && game->collectibles > 0)
			return ;
		if (game->collectibles == 1 && game->map[ny][nx] == 'C')
		{
			mlx_destroy_image(game->mlx, game->exit.img);
			game->exit.img = mlx_xpm_file_to_image(game->mlx,
					"xpm/openexit.xpm", &game->exit.width, &game->exit.height);
		}
		if (game->map[ny][nx] == 'E' && game->collectibles == 0)
			you_won(game);
		if (game->map[ny][nx] == 'C')
			game->collectibles--;
		game->map[game->player_y][game->player_x] = '0';
		game->player_x = nx;
		game->player_y = ny;
		game->map[ny][nx] = 'P';
		game->moves++;
		ft_printf("Moves: %d\n", game->moves);
	}
}

int	handle_input(int key, t_game *game)
{
	if (key == 65307)
		close_game(game);
	else if ((key == 'w' || key == 65362) && game->player_y > 0)
		move(game, game->player_x, game->player_y - 1);
	else if ((key == 's' || key == 65364) && game->player_y < game->height - 1)
		move(game, game->player_x, game->player_y + 1);
	else if ((key == 'a' || key == 65361) && game->player_x > 0)
		move(game, game->player_x - 1, game->player_y);
	else if ((key == 'd' || key == 65363) && game->player_x < game->width - 1)
		move(game, game->player_x + 1, game->player_y);
	else if (key == 'o')
		attack(game);
	render_map(game);
	return (0);
}
