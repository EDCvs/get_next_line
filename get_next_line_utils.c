/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ichimvis <ichimvis@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 10:30:54 by ichimvis          #+#    #+#             */
/*   Updated: 2026/11/30 13:12:28 by ichimvis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	return (NULL);
}

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*output;
	char	*temp;

	if (!s1 || !s2)
		return (NULL);
	output = malloc((ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!output)
		return (NULL);
	temp = output;
	while (*s1)
		*temp++ = *s1++;
	while (*s2)
		*temp++ = *s2++;
	*temp = '\0';
	return (output);
}

void	ft_bzero(void *s, size_t n)
{
	char	*str;
	size_t	i;

	str = (char *)s;
	i = 0;
	while (i < n)
	{
		str[i] = '\0';
		i++;
	}
}

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t	total;
	void	*space;

	if (nmemb == 0 || size == 0)
		total = 1;
	else
	{
		if (nmemb > SIZE_MAX / size)
			return (NULL);
		total = nmemb * size;
	}
	space = malloc(total);
	if (space == NULL)
		return (NULL);
	ft_bzero(space, total);
	return (space);
}
