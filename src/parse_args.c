/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 22:13:19 by yukmiyah          #+#    #+#             */
/*   Updated: 2025/11/30 22:13:19 by yukmiyah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

long	ft_atol(const char *s)
{
	long	sign;
	long	num;
	int		i;

	sign = 1;
	num = 0;
	i = 0;
	while (s[i] == ' ' || s[i] == '\t' || s[i] == '\n')
		i++;
	while (s[i] == '-')
	{
		sign *= -1;
		i++;
	}
	while (s[i] >= '0' && s[i] <= '9')
	{
		num = num * 10 + (s[i] - '0');
		if ((sign == 1 && num > INT_MAX)
			|| (sign == -1 && - num < INT_MIN))
			return ((long)INT_MAX + 1L);
		i++;
	}
	if (s[i] != '\0')
		return ((long)INT_MAX + 1L);
	return (num * sign);
}
