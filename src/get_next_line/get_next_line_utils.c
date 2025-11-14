/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/04 15:07:30 by dawwad            #+#    #+#             */
/*   Updated: 2024/07/04 15:07:30 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen2(char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i] != '\0')
		i++;
	return (i);
}

int	ft_hasnl(char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (-1);
	while (s[i] != '\0')
	{
		if (s[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*ft_strjoin(char *main_str, char *buff)
{
	size_t	i;
	size_t	j;
	char	*str;

	if (!main_str)
	{
		main_str = (char *)malloc(1 * sizeof(char));
		main_str[0] = '\0';
	}
	if (!main_str || !buff)
		return (NULL);
	str = malloc(sizeof(char)
			* ((ft_strlen2(main_str) + ft_strlen2(buff)) + 1));
	i = -1;
	j = 0;
	if (main_str)
		while (main_str[++i] != '\0')
			str[i] = main_str[i];
	while (buff[j] != '\0')
		str[i++] = buff[j++];
	str[ft_strlen2(main_str) + ft_strlen2(buff)] = '\0';
	return (free(main_str), str);
}

char	*ft_getline(char *main_str)
{
	int		i;
	char	*str;

	i = 0;
	if (!main_str[i])
		return (NULL);
	while (main_str[i] && main_str[i] != '\n')
		i++;
	str = (char *)malloc(sizeof(char) * (i + 2));
	if (!str)
		return (NULL);
	i = 0;
	while (main_str[i] && main_str[i] != '\n')
	{
		str[i] = main_str[i];
		i++;
	}
	if (main_str[i] == '\n')
	{
		str[i] = main_str[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

char	*ft_trimleft(char *main_str)
{
	int		i;
	int		j;
	char	*str;

	i = 0;
	j = 0;
	while (main_str[i] && main_str[i] != '\n')
		i++;
	if (!main_str[i])
	{
		free(main_str);
		return (NULL);
	}
	str = (char *)malloc(sizeof(char) * (ft_strlen2(main_str) - i + 1));
	if (!str)
		return (NULL);
	i++;
	while (main_str[i])
		str[j++] = main_str[i++];
	str[j] = '\0';
	return (free(main_str), str);
}
