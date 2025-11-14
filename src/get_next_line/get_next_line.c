/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/04 15:07:36 by dawwad            #+#    #+#             */
/*   Updated: 2024/07/04 15:07:36 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_bufferline(int fd, char *main_str)
{
	char	*buff;
	int		bytes;

	buff = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buff)
		return (NULL);
	bytes = 1;
	while (ft_hasnl(main_str) == -1 && bytes != 0)
	{
		bytes = read(fd, buff, BUFFER_SIZE);
		if (bytes == -1)
			return (free(buff), NULL);
		buff[bytes] = '\0';
		main_str = ft_strjoin(main_str, buff);
	}
	return (free(buff), main_str);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*main_str;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (0);
	main_str = ft_bufferline(fd, main_str);
	if (!main_str)
		return (NULL);
	line = ft_getline(main_str);
	main_str = ft_trimleft(main_str);
	return (line);
}
