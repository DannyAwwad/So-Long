/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   attack.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:23:24 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:23:25 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	attack(t_game *game)
{
	if (game->player_state == ATTACKING)
		return ;
	game->player_state = ATTACKING;
	game->attack_anim = 0;
}

void	delete_killed_enemy(t_game *game, int x, int y)
{
	t_enemy	*current;
	t_enemy	*prev;

	current = game->enemies;
	prev = NULL;
	while (current != NULL)
	{
		if (current->x == x && current->y == y)
		{
			if (prev != NULL)
				prev->next = current->next;
			else
				game->enemies = current->next;
			free(current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}

int	*enemy_directions(t_game *game)
{
	int	*surroundings;

	surroundings = malloc(4 * sizeof(int));
	surroundings[0] = 0;
	surroundings[1] = 0;
	surroundings[2] = 0;
	surroundings[3] = 0;
	if (game->player_y > 0
		&& game->map[game->player_y - 1][game->player_x] == 'T')
		surroundings[0] = 1;
	if (game->player_y < game->height - 1
		&& game->map[game->player_y + 1][game->player_x] == 'T')
		surroundings[1] = 1;
	if (game->player_x > 0
		&& game->map[game->player_y][game->player_x - 1] == 'T')
		surroundings[2] = 1;
	if (game->player_x < game->width - 1
		&& game->map[game->player_y][game->player_x + 1] == 'T')
		surroundings[3] = 1;
	return (surroundings);
}

void	kill_enemy(t_game *game)
{
	int	*surroundings;

	surroundings = enemy_directions(game);
	if (surroundings[0] == 1)
	{
		delete_killed_enemy(game, game->player_x, game->player_y - 1);
		game->map[game->player_y - 1][game->player_x] = '0';
	}
	if (surroundings[1] == 1)
	{
		delete_killed_enemy(game, game->player_x, game->player_y + 1);
		game->map[game->player_y + 1][game->player_x] = '0';
	}
	if (surroundings[2] == 1)
	{
		delete_killed_enemy(game, game->player_x - 1, game->player_y);
		game->map[game->player_y][game->player_x - 1] = '0';
	}
	if (surroundings[3] == 1)
	{
		delete_killed_enemy(game, game->player_x + 1, game->player_y);
		game->map[game->player_y][game->player_x + 1] = '0';
	}
	free (surroundings);
}
