/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 19:44:30 by yukmiyah          #+#    #+#             */
/*   Updated: 2025/12/06 19:44:30 by yukmiyah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_all(t_stack *a, t_stack *b)
{
	if (a)
		clear_stack(a);
	if (b)
		clear_stack(b);
}

static void	put_error(t_stack *a, t_stack *b)
{
	free_all(a, b);
	write(2, "Error\n", 6);
	exit(1);
}

static void	parse_and_fill(t_stack *a, int argc, char **argv)
{
	char	**nums;
	int		i;
	int		j;
	long	val;

	i = 1;
	while (i < argc)
	{
		nums = ft_split(argv[i], ' ');
		if (!nums)
			put_error(a, NULL);
		j = 0;
		while (nums[j])
		{
			if (check_is_digits(nums[j]) == 1)
				put_error(a, NULL);
			val = ft_atol(nums[j]);
			if (!val_error(a, val))
				put_error(a, NULL);
			push_back(a, (int)val);
			j ++;
		}
		free_split(nums);
		i ++;
	}
}

static void	dispatch_sort(t_stack *a, t_stack *b)
{
	if (is_sorted(a))
		return ;
	if (a->size == 2)
		sa(a);
	else if (a->size == 3)
		sort_three(a);
	else if (a->size == 4)
		sort_four(a, b);
	else if (a->size <= 5)
		sort_five(a, b);
	else if (a->size <= 10)
		sort_small(a, b);
	else
		radix_sort(a, b);
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;

	if (argc < 2)
		return (0);
	init_stack(&a);
	init_stack(&b);
	parse_and_fill(&a, argc, argv);
	compress_indices(&a);
	dispatch_sort(&a, &b);
	free_all(&a, &b);
	return (0);
}
