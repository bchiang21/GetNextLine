/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchiang <bchiang@student.42singapore.sg>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 17:56:14 by bchiang           #+#    #+#             */
/*   Updated: 2025/12/16 17:56:17 by bchiang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

char	*ft_line(char *stash)
{
	char	*line;
	int		i;

	i = 0;
	if (!stash || !stash[0])
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	line = ft_calloc(i + 2, sizeof(char));
	if (!line)
		return (NULL);
	ft_memcpy(line, stash, i);
	if (stash[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*ft_next(char *stash)
{
	int		i;
	int		j;
	char	*next;

	if (!stash)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
	{
		free(stash);
		return (NULL);
	}
	next = ft_calloc(ft_strlen(stash) - i, sizeof(char));
	if (!next)
		return (NULL);
	i++;
	j = 0;
	while (stash[i])
		next[j++] = stash[i++];
	next[j] = '\0';
	free(stash);
	return (next);
}

char	*ft_join(char *stash, char *buf, int buf_len)
{
	char	*new;
	int		stash_len;

	if (!stash || !buf)
		return (NULL);
	stash_len = ft_strlen(stash);
	new = (char *)malloc(stash_len + buf_len + 1);
	if (!new)
		return (NULL);
	ft_memcpy(new, stash, stash_len);
	ft_memcpy(new + stash_len, buf, buf_len);
	new[stash_len + buf_len] = '\0';
	free(stash);
	return (new);
}

char	*read_file(int fd, char *stash)
{
	char	*buffer;
	int		byte_read;

	if (!stash)
		stash = ft_calloc(1, 1);
	if (!stash)
		return (NULL);
	buffer = (char *)malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(stash), NULL);
	byte_read = 1;
	while (byte_read > 0 && !ft_strchr(stash, '\n'))
	{
		byte_read = read(fd, buffer, BUFFER_SIZE);
		if (byte_read < 0)
			return (free(buffer), free(stash), NULL);
		buffer[byte_read] = '\0';
		if (byte_read > 0)
			stash = ft_join(stash, buffer, byte_read);
		if (!stash)
			return (free(buffer), NULL);
	}
	free(buffer);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_file(fd, stash);
	if (!stash)
		return (NULL);
	line = ft_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = ft_next(stash);
	return (line);
}

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

char    *get_next_line(int fd);

int main(void)
{
    int     fd;
    char    *line;

    fd = open("example.txt", O_RDONLY);
    if (fd < 0)
    {
        perror("open");
        return (1);
    }
    while (1)
    {
        line = get_next_line(0);
        if (!line)
            break;
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
