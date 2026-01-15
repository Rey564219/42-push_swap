/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_back.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 20:01:52 by yukmiyah          #+#    #+#             */
/*   Updated: 2025/12/06 20:01:52 by yukmiyah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*new_node(int value)
{
	t_node	*n;

	n = malloc(sizeof(t_node));
	if (!n)
		return (NULL);
	n->value = value;
	n->index = -1;
	n->prev = NULL;
	n->next = NULL;
	return (n);
}

void	push_back(t_stack *s, int value)
{
	t_node	*n;

	n = new_node(value);
	if (!n)
		return ;
	if (s->size == 0)
	{
		s->top = n;
		s->bottom = n;
	}
	else
	{
		n->prev = s->bottom;
		s->bottom->next = n;
		s->bottom = n;
	}
	s->size++;
}
