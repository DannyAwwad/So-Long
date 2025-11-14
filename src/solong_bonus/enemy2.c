/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:23:40 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:23:40 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	you_lost(t_game *game)
{
	ft_printf("You lost!\n");
	close_game(game);
}

void	you_won(t_game *game)
{
	ft_printf("You won!\n");
	close_game(game);
}

void	check_collision(t_game *game)
{
	t_enemy		*enemy;

	enemy = game->enemies;
	while (enemy)
	{
		if (enemy->x == game->player_x && enemy->y == game->player_y)
			you_lost(game);
		enemy = enemy->next;
	}
}

void	move_enemy(t_game *game)
{
	t_enemy	*enemy;
	int		direction;

	enemy = game->enemies;
	while (enemy)
	{
		direction = rand() % 4;
		if (direction == 0 && enemy->y > 0
			&& next_enemy_move(game, enemy, direction))
			move_en(game, enemy, enemy->y - 1, enemy->x);
		if (direction == 1 && enemy->y < game->height
			&& next_enemy_move(game, enemy, direction))
			move_en(game, enemy, enemy->y + 1, enemy->x);
		if (direction == 2 && enemy->x > 0
			&& next_enemy_move(game, enemy, direction))
			move_en(game, enemy, enemy->y, enemy->x - 1);
		if (direction == 3 && enemy->x < game->width
			&& next_enemy_move(game, enemy, direction))
			move_en(game, enemy, enemy->y, enemy->x + 1);
		enemy = enemy->next;
		check_collision(game);
	}
}
