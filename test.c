/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouhou <abouhou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 22:53:14 by abouhou           #+#    #+#             */
/*   Updated: 2026/11/27 19:55:59 by abouhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdarg.h>
#include <limits.h>
# include <stdlib.h>
#include "ft_printf.h"

int	main(void)
{
	char *s = malloc(INT_MAX);
	int i;
	long y = INT_MAX + 1;
	for ( i = 0; i < y; i++)
		s[i] = 'a';
	s[i] = '\0'; 
	int len = ft_printf("%s", s);
	printf("%d", len);
	return (0);
}
