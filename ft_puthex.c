/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouhou <abouhou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 21:56:22 by abouhou           #+#    #+#             */
/*   Updated: 2026/11/28 11:16:41 by abouhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_hex(unsigned long num, char *base)
{
	int	count;
	int	ret;

<<<<<<< HEAD
	count = 0;
=======
>>>>>>> github/master
	if (num >= 16)
	{
		ret = ft_hex(num / 16, base);
		if (ret == -1)
			return (-1);
		count = ret;
	}
	if (ft_putchar(base[num % 16]) == -1)
		return (-1);
	return (count + 1);
}

int	ft_puthex(unsigned long num, char spec)
{
	if (spec == 'x' || spec == 'p')
		return (ft_hex(num, "0123456789abcdef"));
	if (spec == 'X')
		return (ft_hex(num, "0123456789ABCDEF"));
	return (0);
}
