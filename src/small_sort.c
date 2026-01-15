/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort,c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 21:43:49 by yukmiyah          #+#    #+#             */
/*   Updated: 2025/11/30 21:43:49 by yukmiyah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort(t_stack *a, t_stack *b)
{
	if (is_sorted(a))
		return ;
	if (a->size <= 3)
		sort_three(a);
	else if (a->size == 4)
		sort_four(a, b);
	else if (a->size == 5)
		sort_five(a, b);
	else if (a->size <= 10)
		sort_small(a, b);
	else
		radix_sort(a, b);
}

void	sort_three(t_stack *a)
{
	int	a1;
	int	a2;
	int	a3;

	a1 = top(a);
	a2 = second(a);
	a3 = third(a);
	if (a1 < a2 && a2 < a3)
		return ;
	if (a1 > a2 && a1 < a3)
		sa(a);
	else if (a1 > a2 && a2 > a3)
	{
		sa(a);
		rra(a);
	}
	else if (a1 > a3 && a2 < a3)
		ra(a);
	else if (a1 < a2 && a1 > a3)
		rra(a);
	else
	{
		sa(a);
		ra(a);
	}
}

void	sort_four(t_stack *a, t_stack *b)
{
	push_min_to_b(a, b, 0);
	sort_three(a);
	pa(a, b);
	if (a->top->index > a->top->next->index)
		sa(a);
}

void	sort_five(t_stack *a, t_stack *b)
{
	push_min_to_b(a, b, 0);
	push_min_to_b(a, b, 1);
	sort_three(a);
	pa(a, b);
	pa(a, b);
	if (a->top->index > a->top->next->index)
		sa(a);
}

void	sort_small(t_stack *a, t_stack *b)
{
	int	target;

	target = 0;
	while (a->size > 3)
	{
		push_min_to_b(a, b, target);
		target++;
	}
	sort_three(a);
	while (b->size > 0)
		pa(a, b);
}
