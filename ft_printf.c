/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouhou <abouhou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:04:36 by abouhou           #+#    #+#             */
/*   Updated: 2026/11/27 20:41:41 by abouhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print(va_list arg, char spec)
{
	int	count;

	count = 0;
	if (spec == 'c')
		count += ft_putchar(va_arg(arg, int));
	else if (spec == 's')
		count += ft_putstr(va_arg(arg, char *));
	else if (spec == 'p')
		count += ft_putptr(va_arg(arg, void *), spec);
	else if (spec == 'd' || spec == 'i')
		count += ft_putnbr(va_arg(arg, int));
	else if (spec == 'u')
		count += ft_unsigned(va_arg(arg, unsigned int));
	else if (spec == 'x' || spec == 'X')
		count += ft_puthex(va_arg(arg, unsigned int), spec);
	return (count);
		
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		count;

	i = 0;
	count = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
			count += print(args, format[i + 1]);
			if (format[i + 1] == '%')
				count += ft_putchar('%');
			i++;
		}
		else
			count += ft_putchar(format[i]);
		i++;
	}
	va_end(args);
	return (count);
}
