/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/05 16:23:55 by yukmiyah          #+#    #+#             */
/*   Updated: 2025/12/05 16:23:55 by yukmiyah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap_top(t_stack *s)
{
	t_node	*first;
	t_node	*second;

	if (!s || s->size < 2)
		return ;
	first = s->top;
	second = first->next;
	first->next = second->next;
	if (second->next)
		second->next->prev = first;
	second->prev = NULL;
	second->next = first;
	first->prev = second;
	s->top = second;
	if (s->size == 2)
		s->bottom = first;
}

void	push_node(t_stack *from, t_stack *to)
{
	t_node	*n;

	if (!from || from->size == 0)
		return ;
	n = from->top;
	from->top = n->next;
	if (from->top)
		from->top->prev = NULL;
	else
		from->bottom = NULL;
	from->size--;
	n->prev = NULL;
	n->next = to->top;
	if (to->top)
		to->top->prev = n;
	else
		to->bottom = n;
	to->top = n;
	to->size++;
}

void	rotate_stack(t_stack *s)
{
	t_node	*n;

	if (!s || s->size < 2)
		return ;
	n = s->top;
	s->top = n->next;
	s->top->prev = NULL;
	n->next = NULL;
	n->prev = s->bottom;
	s->bottom->next = n;
	s->bottom = n;
}

void	rev_rotate_stack(t_stack *s)
{
	t_node	*n;

	if (!s || s->size < 2)
		return ;
	n = s->bottom;
	s->bottom = n->prev;
	s->bottom->next = NULL;
	n->prev = NULL;
	n->next = s->top;
	s->top->prev = n;
	s->top = n;
}
