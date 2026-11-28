/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouhou <abouhou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:00:48 by abouhou           #+#    #+#             */
/*   Updated: 2026/11/27 13:31:17 by abouhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr(int n)
{
	char	save;
	long	nb;
	int 	count;
	int 	ret;

	ret = 0;
	count = 0;
	nb = n;
	if (nb < 0)
	{
		if (write(1, "-", 1) == -1);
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
	save = nb % 10 + '0';
	if (ft_putchar(save) == -1)
		return (-1);
	return (count + 1);
}
