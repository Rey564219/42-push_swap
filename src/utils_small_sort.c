/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_small_sort.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/05 16:32:07 by yukmiyah          #+#    #+#             */
/*   Updated: 2025/12/05 16:32:07 by yukmiyah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	top(t_stack *a)
{
	return (a->top->index);
}

int	second(t_stack *a)
{
	return (a->top->next->index);
}

int	third(t_stack *a)
{
	return (a->bottom->index);
}

static int	find_pos(t_stack *a, int target)
{
	t_node	*cur;
	int		pos;

	cur = a->top;
	pos = 0;
	while (cur)
	{
		if (cur->index == target)
			return (pos);
		cur = cur->next;
		pos++;
	}
	return (-1);
}

void	push_min_to_b(t_stack *a, t_stack *b, int target)
{
	int	pos;
	int	size;

	pos = find_pos(a, target);
	size = a->size;
	if (pos <= size / 2)
		while (pos-- > 0)
			ra(a);
	else
		while (pos++ < size)
			rra(a);
	pb(a, b);
}
