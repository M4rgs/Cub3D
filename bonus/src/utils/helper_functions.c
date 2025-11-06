/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_functions.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tamounir <tamounir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 18:55:35 by tamounir          #+#    #+#             */
/*   Updated: 2025/11/06 19:10:57 by tamounir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d_bonus.h"

static int	isvalid(char c, const char *set)
{
	while (*set)
	{
		if (c == *set)
			return (1);
		set++;
	}
	return (0);
}

static size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;

	i = 0;
	if (dstsize == 0)
		return (ft_strlen(src));
	while (src[i] && i < (dstsize - 1))
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (ft_strlen(src));
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t		len;
	char const	*start;
	char const	*end;
	char		*p;

	if (!s1)
		return (NULL);
	if (!set)
		return (ft_strdup(s1));
	end = s1 + ft_strlen(s1) - 1;
	start = s1;
	while (start && isvalid(*start, set))
		start++;
	while (end > start && isvalid(*end, set))
		end--;
	len = end - start + 1;
	p = malloc(len + 1);
	if (!p)
		return (NULL);
	ft_strlcpy(p, start, len + 1);
	p[len] = '\0';
	return (p);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*p;
	size_t	ln;
	size_t	i;

	i = 0;
	if (!s)
		return (NULL);
	if (start >= ft_strlen(s))
		return (ft_strdup(""));
	ln = ft_strlen(s) - start;
	if (len > ln)
		len = ln;
	p = malloc(len + 1);
	if (!p)
		return (NULL);
	while (i < len && s[i])
	{
		p[i] = s[start + i];
		i++;
	}
	p[i] = '\0';
	return (p);
}

int	ft_isdigit(int c)
{
	if (c >= 48 && c <= 57)
		return (1);
	return (0);
}
