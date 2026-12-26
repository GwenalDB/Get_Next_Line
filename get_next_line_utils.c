/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelpech <gdelpech@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 11:11:34 by gdelpech          #+#    #+#             */
/*   Updated: 2026/12/25 02:46:08 by gdelpech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <unistd.h>
#include <stdlib.h>

unsigned int	ft_lstsize(t_list *lst)
{
	unsigned int	len;

	len = 0;
	while (lst != NULL)
	{
		len++;
		lst = lst->next;
	}
	return (len);
}

void	*dequeue(t_list **lst)
{
	void	*res;
	t_list	*p;

	if (lst == NULL || *lst == NULL)
		return (NULL);
	res = (*lst)->content;
	p = *lst;
	*lst = (*lst)->next;
	free(p);
	return (res);
}

int	enqueue(t_list **lst, void *content)
{
	t_list	*new;
	t_list	*q;

	if (lst == NULL || content == NULL)
		return (0);
	new = malloc(sizeof(t_list));
	if (new == NULL)
		return (0);
	new -> content = content;
	new -> next = NULL;
	if (*lst == NULL)
		*lst = new;
	else
	{
		q = *lst;
		while (q->next != NULL)
			q = q->next;
		q->next = new;
	}
	return (1);
}

void	libere_liste(t_list **lst)
{
	if (lst == NULL)
		return ;
	while (*lst != NULL)
	{
		free((*lst)->content);
		dequeue(lst);
	}
}

size_t	ft_strlcat(char *dst, const char *src, size_t dsize)
{
	size_t	len_dst;
	size_t	len_src;
	size_t	i;

	len_dst = 0;
	len_src = 0;
	i = 0;
	while (dst[len_dst] != '\0' && len_dst < dsize)
		len_dst++;
	while (src[len_src] != '\0')
		len_src++;
	if (dsize == 0 || len_dst == dsize)
		return (dsize + len_src);
	while (src[i] != '\0' && len_dst + i + 1 < dsize)
	{
		dst[len_dst + i] = src[i];
		i++;
	}
	dst[len_dst + i] = '\0';
	return (len_dst + len_src);
}