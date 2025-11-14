/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dawwad <dawwad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/04 15:07:34 by dawwad            #+#    #+#             */
/*   Updated: 2024/07/04 15:07:34 by dawwad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

size_t	ft_strlen2(char *s);
int		ft_hasnl(char *s);
char	*ft_strjoin(char *main_str, char *buff);
char	*ft_getline(char *main_str);
char	*ft_trimleft(char *main_str);
char	*ft_bufferline(int fd, char *main_str);
char	*get_next_line(int fd);

#endif