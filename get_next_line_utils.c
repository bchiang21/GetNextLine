/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchiang <bchiang@student.42singapore.sg>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 17:56:23 by bchiang           #+#    #+#             */
/*   Updated: 2025/12/16 17:56:26 by bchiang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	int	i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)(s + i));
		i++;
	}
	if ((char)c == '\0')
		return ((char *)(s + i));
	return (NULL);
}

void	ft_memcpy(char *dst, const char *src, int n)
{
	int	i;

	i = 0;
	if (!dst || !src || n <= 0)
		return ;
	while (i < n)
	{
		dst[i] = src[i];
		i++;
	}
}

void	*ft_calloc(size_t element_count, size_t element_size)
{
	char	*res;

	res = (char *)malloc(element_size * element_count);
	if (!res)
		return (NULL);
	ft_bzero(res, element_size * element_count);
	return ((void *)res);
}

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*p;

	p = (unsigned char *)s;
	while (n > 0)
	{
		*p = 0;
		p++;
		n--;
	}
}
