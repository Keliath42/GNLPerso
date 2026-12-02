/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kpuythor <kevin.puythorac@learner.42.te    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 13:12:57 by kpuythor          #+#    #+#             */
/*   Updated: 2026/11/30 17:04:25 by kpuythor         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

void	*ft_memcpy(void *dest, const void *src, size_t count)
{
	size_t				i;
	unsigned char		*temp_dest;
	const unsigned char	*temp_src;

	temp_dest = (unsigned char *)dest;
	temp_src = (const unsigned char *)src;
	i = 0;
	while (i < count)
	{
		temp_dest[i] = temp_src[i];
		i++;
	}
	return (dest);
}

static char	*return_in_stash(char *stash, char *line, char *tmp)
{
	char	*temp_stash;
	int		j;

	j = 0;
	while (stash[j] != '\n')
		j++;
	temp_stash = ft_substr(stash, 0, j + 1);
	if (!temp_stash)
	{
		free(line);
		return (NULL);
	}
	line = ft_strjoin(line, temp_stash);
	free(temp_stash);
	ft_memmove(stash, &stash[j + 1], ft_strlen(stash) - j);
	free(tmp);
	return (line);
}

static char	*read_line(char *stash, int fd, char *line)
{
	char		*tmp;
	ssize_t		i;

	i = 1;
	while (i > 0)
	{
		tmp = line;
		if (ft_strchr(stash, '\n') != NULL)
			return (line = return_in_stash(stash, line, tmp));
		line = ft_strjoin(line, stash);
		free(tmp);
		if (!line)
			return (NULL);
		i = read(fd, stash, BUFFER_SIZE);
		if (i < 0)
		{
			free(line);
			return (NULL);
		}
		stash[i] = '\0';
	}
	return (line);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	stash[BUFFER_SIZE + 1];

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = ft_strdup("");
	if (!line)
		return (NULL);
	line = read_line(stash, fd, line);
	if (line == NULL)
		return (NULL);
	if (line[0] == '\0')
	{
		free(line);
		return (NULL);
	}
	return (line);
}

/*#include <stdio.h>
#include <fcntl.h>
int	main()
{
	char *line;
	int	fd = open("test.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	return (0);
}*/
