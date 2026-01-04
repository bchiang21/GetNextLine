/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchiang bchiang@student.42singapore.sg>   +#+  +:+       +#+         */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 17:56:34 by bchiang           #+#    #+#             */
/*   Updated: 2025/12/16 17:56:36 by bchiang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif

char	*get_next_line(int fd);
char	*read_file(int fd, char *stash);

char	*ft_line(char *stash);
char	*ft_next(char *stash);
//char	*ft_join(char *stash, char *buf, int buf_len);

int		ft_strlen(const char *s);
char	*ft_strchr(const char *s, int c);
void	ft_memcpy(char *dst, const char *src, int n);

void	*ft_calloc(size_t count, size_t size);
void	ft_bzero(void *s, size_t n);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_join_and_free(char *stash, char *buffer);

#endif
