/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gprovenz <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:56:41 by gprovenz          #+#    #+#             */
/*   Updated: 2026/12/09 22:56:45 by gprovenz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

// return (ft + 1)
// return (1)
size_t	ft_puthex(unsigned long nbr, bool caps)
{
	char	tmp;
	char	*base;

	if (caps)
		base = "0123456789ABCDEF";
	else
		base = "0123456789abcdef";
	tmp = base[nbr % 16];
	if (nbr > 15)
		return (ft_puthex(nbr / 16, caps) + (write(1, &tmp, 1) > 0));
	return (write(1, &tmp, 1));
}

size_t	ft_putptr(unsigned long ptr)
{
	if (!ptr)
		return (write(1, "(nil)", 5));
	return (write(1, "0x", 2) + ft_puthex(ptr, 0));
}

// return (ft + 1)
// return (1)
size_t	ft_putunbr(unsigned int n)
{
	char	tmp;

	tmp = n % 10 + '0';
	if (n > 9)
		return (ft_putunbr(n / 10) + (write(1, &tmp, 1) > 0));
	return (write(1, &tmp, 1));
}

size_t	ft_putnbr(int n)
{
	if (n < 0)
		return (write(1, "-", 1) + ft_putunbr(-(long)n));
	return (ft_putunbr(n));
}
