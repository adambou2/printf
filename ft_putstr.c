/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouhou <abouhou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:17:24 by abouhou           #+#    #+#             */
/*   Updated: 2026/11/28 13:31:21 by abouhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	ft_putstr(char *str)
{
	ssize_t	len;

	if (!str)
	{
		if (write(1, "(null)", 6) < 6)
			return (-1);
		return (6);
	}
	len = ft_strlen(str);
	if (write(1, str, len) < len)
		return (-1);
	return (len);
}
