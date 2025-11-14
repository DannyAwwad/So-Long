/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:24:50 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:24:50 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

long long	get_time_in_milliseconds(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	animation_state(t_game *game)
{
	if (game->player_state == IDLE)
		player_anim(game);
	else if (game->player_state == ATTACKING)
	{
		attack_anim(game);
		if (game->player_state == IDLE)
			kill_enemy(game);
	}
}

int	game_loop(t_game *game)
{
	static long long	last_move = 0;
	long long			current_time;
	static long long	last_anim = 0;

	current_time = get_time_in_milliseconds();
	if (current_time - last_anim >= 100)
	{
		animation_state(game);
		enemy_anim(game);
		col_anim(game);
		last_anim = current_time;
	}
	if (current_time - last_move >= 1500)
	{
		move_enemy(game);
		last_move = current_time;
		check_collision(game);
	}
	render_map(game);
	return (0);
}
