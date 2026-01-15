/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 21:35:07 by yukmiyah          #+#    #+#             */
/*   Updated: 2025/11/30 21:35:07 by yukmiyah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*prev;
	struct s_node	*next;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
}	t_stack;

void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);
void	sort(t_stack *a, t_stack *b);
void	radix_sort(t_stack *a, t_stack *b);
void	sort(t_stack *a, t_stack *b);
void	sort_three(t_stack *a);
void	sort_four(t_stack *a, t_stack *b);
void	sort_five(t_stack *a, t_stack *b);
void	sort_small(t_stack *a, t_stack *b);
void	compress_indices(t_stack *a);
int		is_sorted(t_stack *a);
long	ft_atol(const char *s);
t_node	*new_node(int value);
void	push_back(t_stack *s, int value);
int		top(t_stack *a);
int		second(t_stack *a);
int		third(t_stack *a);
void	push_min_to_b(t_stack *a, t_stack *b, int target);
void	swap_top(t_stack *s);
void	push_node(t_stack *from, t_stack *to);
void	rev_rotate_stack(t_stack *s);
void	rotate_stack(t_stack *s);
int		calc_bit_len(int max_index);
int		get_max_index(t_stack *a);
void	init_stack(t_stack *s);
void	clear_stack(t_stack *s);
int		has_duplicate(t_stack *s, int value);
char	**ft_split(char const *s, char c);
void	free_split(char **s);
int		check_is_digits(const char *s);
int		val_error(t_stack *a, long val);
#endif