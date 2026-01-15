/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compress.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 22:14:40 by yukmiyah          #+#    #+#             */
/*   Updated: 2025/11/30 22:14:40 by yukmiyah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	*array_copy(t_stack *a)
{
	int		*arr;
	t_node	*cur;
	int		i;

	arr = malloc(sizeof(int) * a->size);
	if (!arr)
		return (NULL);
	cur = a->top;
	i = 0;
	while (cur)
	{
		arr[i++] = cur->value;
		cur = cur->next;
	}
	return (arr);
}

static void	array_sort(int *arr, int n)
{
	int	i;
	int	j;
	int	tmp;

	i = 1;
	while (i < n)
	{
		tmp = arr[i];
		j = i - 1;
		while (j >= 0 && arr[j] > tmp)
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = tmp;
		i++;
	}
}

static int	binary_search(int *arr, int n, int value)
{
	int	l;
	int	r;
	int	m;

	l = 0;
	r = n - 1;
	while (l <= r)
	{
		m = (l + r) / 2;
		if (arr[m] == value)
			return (m);
		else if (arr[m] < value)
			l = m + 1;
		else
			r = m - 1;
	}
	return (-1);
}

void	compress_indices(t_stack *a)
{
	int		*arr;
	int		i;
	t_node	*cur;

	arr = array_copy(a);
	if (!arr)
		return ;
	array_sort(arr, a->size);
	cur = a->top;
	while (cur)
	{
		i = binary_search(arr, a->size, cur->value);
		cur->index = i;
		cur = cur->next;
	}
	free(arr);
}
