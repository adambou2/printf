/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unsigned.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouhou <abouhou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:40:23 by abouhou           #+#    #+#             */
/*   Updated: 2026/11/27 19:54:09 by abouhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_unsigned(unsigned int n)
{
	char			save;
	int 			count;
	int 			ret;
	unsigned long	nb;

	ret = 0;
	count = 0;
	nb = n;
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