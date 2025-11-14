/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:23:39 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:23:40 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	add_enemy(t_enemy **enemies, int x, int y)
{
	t_enemy	*enemy;

	enemy = (t_enemy *)malloc(sizeof(t_enemy));
	if (!enemy)
		return ;
	enemy->x = x;
	enemy->y = y;
	enemy->next = NULL;
	if (!enemies || !*enemies)
	{
		*enemies = enemy;
		return ;
	}
	enemy->next = *enemies;
	*enemies = enemy;
}

void	free_enemy(t_game *game)
{
	t_enemy		*enemies;
	t_enemy		*prev;

	enemies = game->enemies;
	while (enemies)
	{
		prev = enemies;
		enemies = enemies->next;
		free(prev);
	}
	game->enemies = NULL;
}

int	valid_cell(char c)
{
	return (c == 'P' || c == '0');
}

int	next_enemy_move(t_game *game, t_enemy *enemy, int direction)
{
	if (direction == 0)
		if (valid_cell(game->map[enemy->y - 1][enemy->x]))
			return (1);
	if (direction == 1)
		if (valid_cell(game->map[enemy->y + 1][enemy->x]))
			return (1);
	if (direction == 2)
		if (valid_cell(game->map[enemy->y][enemy->x - 1]))
			return (1);
	if (direction == 3)
		if (valid_cell(game->map[enemy->y][enemy->x + 1]))
			return (1);
	return (0);
}

void	move_en(t_game *game, t_enemy *enemy, int newy, int newx)
{
	game->map[enemy->y][enemy->x] = '0';
	game->map[newy][newx] = 'T';
	enemy->x = newx;
	enemy->y = newy;
}
