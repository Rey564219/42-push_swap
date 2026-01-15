/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 21:58:35 by yukmiyah          #+#    #+#             */
/*   Updated: 2025/11/30 21:58:35 by yukmiyah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	radix_pass(t_stack *a, t_stack *b, int bit)
{
	int	size;
	int	j;

	size = a->size;
	j = 0;
	while (j < size)
	{
		if (((a->top->index >> bit) & 1) == 0)
			pb(a, b);
		else
			ra(a);
		j++;
	}
	while (b->size > 0)
		pa(a, b);
}

void	radix_sort(t_stack *a, t_stack *b)
{
	int	i;
	int	max_bits;

	i = 0;
	max_bits = calc_bit_len(get_max_index(a));
	if (max_bits == 0)
		return ;
	while (i < max_bits)
	{
		radix_pass(a, b, i);
		if (is_sorted(a))
			break ;
		i++;
	}
}
