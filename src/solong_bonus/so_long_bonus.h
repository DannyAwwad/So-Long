/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:24:44 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:24:44 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_BONUS_H
# define SO_LONG_BONUS_H

# include "../libft/libft.h"
# include "../get_next_line/get_next_line.h"
# include "../ft_printf/ft_printf.h"
# include "../../mlx/mlx.h"
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/time.h>

# define RES 64

typedef struct s_img
{
	void	*img;
	int		width;
	int		height;
}	t_img;

typedef struct s_enemy
{
	int				x;
	int				y;
	struct s_enemy	*next;
}	t_enemy;

typedef enum e_state
{
	IDLE,
	ATTACKING
}	t_state;

typedef struct s_game
{
	void	*mlx;
	void	*win;
	int		width;
	int		height;
	char	**map;
	t_img	wall;
	t_img	collectible;
	t_img	exit;
	t_img	player;
	t_img	floor;
	t_img	enemy;
	int		player_x;
	int		player_y;
	int		collectibles;
	int		moves;
	t_enemy	*enemies;
	int		player_anim;
	int		enemy_anim;
	int		collectible_anim;
	int		attack_anim;
	t_state	player_state;
}	t_game;

void	ragequit(char *message, t_game *game);
void	free_resources(t_game *game);
void	create_map(t_game *game, char *map_name);
void	free_map(t_game *game);
void	xpm_to_image(t_game *game);
void	player_pos(t_game *game);
void	create_map_grid(t_game *game, char *map_name);
int		render_map(t_game *game);
int		col_count(t_game *game);
int		check_paths(t_game *game, char *map_name);
int		iselement(char c);
int		check_borders(t_game *game);
int		check_element_count(t_game *game);
int		check_elements(t_game *game);
int		check_map_extention(char *argv2);
int		check_shape(t_game *game);
int		close_game(t_game *game);
int		handle_input(int key, t_game *game);
void	add_enemy(t_enemy **enemies, int x, int y);
void	free_enemy(t_game *game);
int		next_enemy_move(t_game *game, t_enemy *enemy, int direction);
void	move_en(t_game *game, t_enemy *enemy, int newy, int newx);
void	you_lost(t_game *game);
void	you_won(t_game *game);
void	check_collision(t_game *game);
void	move_enemy(t_game *game);
int		game_loop(t_game *game);
void	player_anim(t_game *game);
void	enemy_anim(t_game *game);
void	col_anim(t_game *game);
void	attack_anim(t_game *game);
void	attack(t_game *game);
long long		get_time_in_milliseconds(void);
void			kill_enemy(t_game *game);

#endif