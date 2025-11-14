/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:23:42 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:23:42 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

int	valid_map(t_game *game, char *map_name)
{
	if (!check_borders(game) || !check_element_count(game))
		return (0);
	if (!check_elements(game) || !check_paths(game, map_name))
		return (0);
	if (!check_shape(game))
		return (0);
	return (1);
}

void	fill_game_stats(t_game *game)
{
	int	i;
	int	j;

	i = -1;
	game->moves = 0;
	game->enemy_anim = 0;
	game->player_anim = 0;
	game->collectible_anim = 0;
	game->attack_anim = 0;
	game->player_state = IDLE;
	game->collectibles = col_count(game);
	xpm_to_image(game);
	player_pos(game);
	while (++i < game->height)
	{
		j = -1;
		while (++j < game->width)
		{
			if (game->map[i][j] == 'C')
				game->collectibles++;
			if (game->map[i][j] == 'T')
				add_enemy(&game->enemies, j, i);
		}
	}
}

void	start_game(t_game *game, char *map_name)
{
	create_map(game, map_name);
	game->mlx = mlx_init();
	if (!game->mlx)
	{
		free_map(game);
		ragequit("Error\nFailed to initialize MLX\n", game);
	}
	game->win = mlx_new_window(game->mlx, game->width * RES,
			game->height * RES, "so_long");
	if (!game->win)
	{
		if (game->mlx)
		{
			mlx_destroy_display(game->mlx);
			free(game->mlx);
		}
		free_map(game);
		ft_putstr("Error\nFailed to initialize window\n");
	}
	game->enemies = NULL;
	fill_game_stats(game);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		ragequit("Error\nInvalid argument count\n", &game);
	if (!check_map_extention(argv[1]))
		return (1);
	start_game(&game, argv[1]);
	if (!valid_map(&game, argv[1]))
	{
		free_resources(&game);
		return (1);
	}
	if (!game.mlx)
		start_game(&game, argv[1]);
	mlx_hook(game.win, 2, 1L << 0, handle_input, &game);
	mlx_hook(game.win, 17, 0, close_game, &game);
	mlx_loop_hook(game.mlx, game_loop, &game);
	mlx_loop(game.mlx);
	return (0);
}
