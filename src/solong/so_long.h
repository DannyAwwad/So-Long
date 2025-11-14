/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:23:12 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:23:12 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../libft/libft.h"
# include "../get_next_line/get_next_line.h"
# include "../ft_printf/ft_printf.h"
# include "../../mlx/mlx.h"
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>

# define RES 64

typedef struct s_img
{
	void	*img;
	int		width;
	int		height;
}	t_img;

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
	int		player_x;
	int		player_y;
	int		collectibles;
	int		moves;
}	t_game;

void	ragequit(char *message);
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

#endif