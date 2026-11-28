/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouhou <abouhou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:04:36 by abouhou           #+#    #+#             */
/*   Updated: 2026/11/28 13:37:42 by abouhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print(va_list arg, char spec)
{
	if (spec == 'c')
		return (ft_putchar(va_arg(arg, int)));
	if (spec == 's')
		return (ft_putstr(va_arg(arg, char *)));
	if (spec == 'p')
		return (ft_putptr(va_arg(arg, void *), spec));
	if (spec == 'd' || spec == 'i')
		return (ft_putnbr(va_arg(arg, int)));
	if (spec == 'u')
		return (ft_unsigned(va_arg(arg, unsigned int)));
	if (spec == 'x' || spec == 'X')
		return (ft_puthex(va_arg(arg, unsigned int), spec));
	if (spec == '%')
		return (ft_putchar('%'));
	return (ft_putchar('%') + ft_putchar(spec));
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		count;

	if (!format)
		return (-1);
	i = 0;
	count = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%' && !format[i + 1])
		{
			va_end(args);
			return (-1);
		}
		if (format[i] == '%' && format[i + 1])
			count += print(args, format[++i]);
		else
			count += ft_putchar(format[i]);
		i++;
	}
	va_end(args);
	return (count);
}
