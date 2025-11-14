/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:23:21 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:23:22 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	player_anim(t_game *game)
{
	static const char	*idleplayer[4] = {
		"xpm_bonus/PI1.xpm",
		"xpm_bonus/PI2.xpm",
		"xpm_bonus/PI3.xpm",
		"xpm_bonus/PI4.xpm",
	};

	if (game->player_state != IDLE)
		return ;
	if (game->player_anim > 3)
		game->player_anim = 0;
	if (game->player.img)
		mlx_destroy_image(game->mlx, game->player.img);
	game->player.img = mlx_xpm_file_to_image(game->mlx,
			(char*) idleplayer[game->player_anim],
			&game->player.width, &game->player.height);
	game->player_anim++;
}

void	enemy_anim(t_game *game)
{
	static const char	*idleenemy[4] = {
		"xpm_bonus/E1.xpm",
		"xpm_bonus/E2.xpm",
		"xpm_bonus/E3.xpm",
		"xpm_bonus/E4.xpm",
	};

	if (game->enemy_anim > 3)
		game->enemy_anim = 0;
	if (game->enemy.img)
		mlx_destroy_image(game->mlx, game->enemy.img);
	game->enemy.img = mlx_xpm_file_to_image(game->mlx,
			(char*) idleenemy[game->enemy_anim],
			&game->enemy.width, &game->enemy.height);
	game->enemy_anim++;
}

void	col_anim(t_game *game)
{
	static const char	*collect[4] = {
		"xpm_bonus/C1.xpm",
		"xpm_bonus/C2.xpm",
		"xpm_bonus/C3.xpm",
		"xpm_bonus/C4.xpm",
	};

	if (game->collectible_anim > 3)
		game->collectible_anim = 0;
	if (game->collectible.img)
		mlx_destroy_image(game->mlx, game->collectible.img);
	game->collectible.img = mlx_xpm_file_to_image(game->mlx,
			(char*) collect[game->collectible_anim],
			&game->collectible.width, &game->collectible.height);
	game->collectible_anim++;
}

void	attack_anim(t_game *game)
{
	static const char	*attackanim[5] = {
		"xpm_bonus/A1.xpm",
		"xpm_bonus/A2.xpm",
		"xpm_bonus/A3.xpm",
		"xpm_bonus/A4.xpm",
		"xpm_bonus/A5.xpm",
	};

	if (game->attack_anim > 4)
	{
		game->player_state = IDLE;
		game->attack_anim = 0;
		return ;
	}
	if (game->player.img)
		mlx_destroy_image(game->mlx, game->player.img);
	game->player.img = mlx_xpm_file_to_image(game->mlx,
			(char*) attackanim[game->attack_anim],
			&game->player.width, &game->player.height);
	game->attack_anim++;
}
