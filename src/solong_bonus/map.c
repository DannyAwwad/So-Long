/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:24:35 by dawwad            #+#    #+#             */
/*   Updated: 2024/08/21 15:24:35 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	check_line_width(char *line, int *curr, int *temp, int fd)
{
	*curr = ft_strlen(line);
	if (ft_strchr(line, '\n'))
		*curr -= 1;
	if (ft_strchr(line, '\r'))
		*curr -= 1;
	if (*temp && *temp != *curr)
	{
		ft_putstr("Error\nWidth mismatch\n");
		while (line)
		{
			free(line);
			line = get_next_line(fd);
		}
		close(fd);
		exit(1);
	}
	*temp = *curr;
}

void	fill_map_stats(t_game *game, char *map_name, int h, int w)
{
	int	fd;
	int	i;

	i = -1;
	game->height = h;
	game->width = w;
	game->map = (char **)malloc(h * sizeof(char *));
	if (!game->map)
		ragequit("Error\nFailed to load map\n", game);
	fd = open(map_name, O_RDONLY);
	while (++i < game->height)
	{
		game->map[i] = get_next_line(fd);
		game->map[i][w] = '\0';
	}
	close(fd);
}

void	create_map(t_game *game, char *map_name)
{
	char	*line;
	int		fd;
	int		h;
	int		w;
	int		temp;

	temp = 0;
	h = 0;
	w = 0;
	fd = open(map_name, O_RDONLY);
	if (fd < 0)
		ragequit("Error\nError opening file\n", game);
	line = get_next_line(fd);
	while (line)
	{
		check_line_width(line, &w, &temp, fd);
		h++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	fill_map_stats(game, map_name, h, w);
}

void	create_map_grid(t_game *game, char *map_name)
{
	int	fd;
	int	i;

	i = 0;
	fd = open(map_name, O_RDONLY);
	if (fd < 0)
		ragequit("Error\nError opening file\n", game);
	game->map = (char **)malloc(game->height * sizeof(char *));
	while (i < game->height)
	{
		game->map[i] = get_next_line(fd);
		game->map[i][game->width] = '\0';
		i++;
	}
	close(fd);
}
