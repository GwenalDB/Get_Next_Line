/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelpech <gdelpech@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 11:11:32 by gdelpech          #+#    #+#             */
/*   Updated: 2026/12/26 01:50:26 by gdelpech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <unistd.h>
#include <stdlib.h>

#include <stdio.h>

static t_list	*stash = NULL;

char	*ft_strchr(const char *s, int c)
{
	while (*s != '\0')
	{
		if ((unsigned char)(*s) == (unsigned char)c)
			return ((char *)s);
		s++;
	}
	if ((unsigned char)c == '\0')
		return ((char *)s);
	return (NULL);
}

char	*get_next_line(int fd)
{
	t_list		*l;
	char		*res;
	char		*tmp;
	size_t		size;
	ssize_t		r;

	l = NULL;
	r = 1;
	while (stash != NULL)
	{
		res = dequeue(&stash);
		if (ft_strchr(res, '\n') != NULL)
		{
			tmp = malloc(sizeof(char) * (BUFFER_SIZE + 1));
			if (tmp == NULL)
			{
				libere_liste(&l);
				free(res);
				return (NULL);
			}
			*tmp = '\0';
			ft_strlcat(tmp, ft_strchr(res, '\n') + 1, BUFFER_SIZE + 1);
			if (!enqueue(&stash, tmp))
			{
				libere_liste(&l);
				free(res);
				free(tmp);
				return (NULL);
			}
			ft_strchr(res, '\n')[1] = '\0';
		}
		if (!enqueue(&l, res))
		{
			libere_liste(&l);
			free(res);
			return (NULL);
		}
	}
	while (r && (l == NULL || ft_strchr(res, '\n') == NULL))
	{
		res = malloc(sizeof(char) * (BUFFER_SIZE + 1));
		if (res == NULL)
		{
			libere_liste(&l);
			return (NULL);
		}
		r = read(fd, res, BUFFER_SIZE);
		if (r == -1 || (r > 0 && !enqueue(&l, res)))
		{
			libere_liste(&l);
			free(res);
			return (NULL);
		}
		res[r] = '\0';
		if (ft_strchr(res, '\n') != NULL)
		{
			tmp = malloc(sizeof(char) * (BUFFER_SIZE + 1));
			if (tmp == NULL)
			{
				libere_liste(&l);
				free(res);
				return (NULL);
			}
			*tmp = '\0';
			ft_strlcat(tmp, ft_strchr(res, '\n') + 1, BUFFER_SIZE + 1);
			if (!enqueue(&stash, tmp))
			{
				libere_liste(&l);
				free(res);
				free(tmp);
				return (NULL);
			}
			ft_strchr(res, '\n')[1] = '\0';
		}
		if (r == 0)
			free(res);
	}
	if (l == NULL)
		return (NULL);
	size = ft_lstsize(l) * BUFFER_SIZE + 1;
	res = malloc(sizeof(char) * size);
	if (res == NULL)
	{
		libere_liste(&l);
		return (NULL);
	}
	res[0] = '\0';
	while (l != NULL)
	{
		tmp = (char *)dequeue(&l);
		ft_strlcat(res, tmp, size);
		free(tmp);
	}
	return (res);
}

#include <fcntl.h>
int main() {
    int		fd;
	char	*line;

	fd = open("./text.txt", O_RDONLY);
	if (fd < 0)
	{
		perror("open");
		return (1);
	}
	line = get_next_line(fd);
	printf("%s", line);
	while (line != NULL)
	{
		line = get_next_line(fd);
		printf("%s", line);
	}
	free(line);
	close(fd);
	return (0);
}