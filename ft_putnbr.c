/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouhou <abouhou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:00:48 by abouhou           #+#    #+#             */
/*   Updated: 2026/11/28 09:57:13 by abouhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr(int n)
{
	long	nb;
	int		count;
	int		ret;

	count = 0;
	nb = n;
	if (nb < 0)
	{
<<<<<<< HEAD
		if (ft_putchar('-') == -1)
=======
		if (write(1, "-", 1) == -1);
>>>>>>> github/master
			return (-1);
		count++;
		nb = -nb;
	}
	if (nb >= 10)
	{
		ret = ft_putnbr(nb / 10);
		if (ret == -1)
			return (-1);
		count += ret;
	}
	if (ft_putchar(nb % 10 + '0') == -1)
		return (-1);
	return (count + 1);
}
