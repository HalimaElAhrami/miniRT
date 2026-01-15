/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 21:35:43 by lasoubai          #+#    #+#             */
/*   Updated: 2024/11/15 20:49:35 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <limits.h>

int	ft_atoi(const char *nptr)
{
	int				i;
	int				sign;
	unsigned long	f;

	f = 0;
	sign = 1;
	i = 0;
	while (nptr[i] == 32 || (nptr[i] <= 13 && nptr[i] >= 9))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = sign * -1;
		i++;
	}
	while (nptr[i] <= '9' && nptr[i] >= '0')
	{
		f = f * 10 + nptr[i] - 48;
		if (f >= LONG_MAX && sign == 1)
			return (-1);
		if (f > LONG_MAX && sign == -1)
			return (0);
		i++;
	}
	return (f * sign);
}
