/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 12:56:54 by kpuythor          #+#    #+#             */
/*   Updated: 2026/11/30 16:05:45 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*dest;
	int		dest_size;
	int		i;
	int		j;

	dest_size = ft_strlen(s1) + ft_strlen(s2);
	i = 0;
	j = 0;
	dest = malloc((dest_size + 1) * sizeof(char));
	if (!dest)
		return (NULL);
	while (s1[i])
	{
		dest[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		dest[i] = s2[j];
		i++;
		j++;
	}
	dest[i] = '\0';
	return (dest);
}

void	*ft_memmove(void *dest, const void *src, size_t count)
{
	unsigned char		*temp_dest;
	const unsigned char	*temp_src;

	temp_dest = dest;
	temp_src = src;
	if (src > dest)
		return (ft_memcpy(dest, src, count));
	else if (src == dest)
		return (dest);
	while (count > 0)
	{
		count--;
		temp_dest[count] = temp_src[count];
	}
	return (dest);
}

char	*ft_strchr(const char *str, int ch)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == (char)ch)
			return ((char *)(&str[i]));
		i++;
	}
	if ((char)ch == '\0')
		return ((char *)(&str[i]));
	return (NULL);
}

char	*ft_strdup(const char *s)
{
	int		i;
	int		len;
	char	*cpy;

	i = 0;
	len = ft_strlen(s);
	cpy = malloc(len * sizeof(char) + 1);
	if (!cpy)
		return (NULL);
	while (s[i])
	{
		cpy[i] = s[i];
		i++;
	}
	cpy[i] = '\0';
	return (cpy);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	size_t	x;
	char	*dest;
	size_t	len_s;

	i = start;
	x = 0;
	len_s = ft_strlen(s);
	if (len_s <= start)
		return (ft_strdup(""));
	else if (len_s - start < len)
		dest = malloc(sizeof(char) * (len_s - start) + 1);
	else
		dest = malloc(sizeof(char) * len + 1);
	if (!dest)
		return (NULL);
	while (s[i] && x < len)
	{
		dest[x] = s[i];
		i++;
		x++;
	}
	dest[x] = '\0';
	return (dest);
}
