/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelpech <gdelpech@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 11:13:37 by gdelpech          #+#    #+#             */
/*   Updated: 2026/12/25 02:16:48 by gdelpech         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 1
#endif

#include <unistd.h>
#include <stdlib.h>

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}					t_list;

unsigned int	ft_lstsize(t_list *lst);
void			*dequeue(t_list **lst);
int				enqueue(t_list **lst, void *content);
void			libere_liste(t_list **lst);
char			*get_next_line(int fd);
size_t			ft_strlcat(char *dst, const char *src, size_t dsize);