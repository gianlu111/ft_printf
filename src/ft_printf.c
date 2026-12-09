/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gprovenz <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 22:22:26 by gprovenz          #+#    #+#             */
/*   Updated: 2026/12/09 22:34:29 by gprovenz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../ft_printf.h"

size_t	ft_parse_specifier(char spec, va_list *args)
{
	if (spec == 'c')
		return (ft_putchar(va_arg(*args, int)));
	else if (spec == 's')
		return (ft_putstr(va_arg(*args, char *)));
	else if (spec == 'p')
		return (ft_putptr(va_arg(*args, unsigned long)));
	else if (spec == 'd' || spec == 'i')
		return (ft_putnbr(va_arg(*args, int)));
	else if (spec == 'u')
		return (ft_putunbr(va_arg(*args, unsigned int)));
	else if (spec == 'x')
		return (ft_puthex(va_arg(*args, unsigned int), 0));
	else if (spec == 'X')
		return (ft_puthex(va_arg(*args, unsigned int), 1));
	else if (spec == '%')
		return (write(1, "%", 1) > 0);
	return (0);
}

// else if (*format != '%') - > copre il caso in cui format = % e format +1 = 0
size_t	ft_handle_format(const char *format, va_list *args)
{
	size_t	char_count;

	char_count = 0;
	while (*format)
	{
		if (*format == '%' && *(format + 1))
			char_count += ft_parse_specifier(*(++format), args);
		else if (*format != '%')
			char_count += (write(1, format, 1) > 0);
		format++;
	}
	va_end(*args);
	return (char_count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;

	if (!format)
		return (-1);
	va_start(args, format);
	return (ft_handle_format(format, &args));
}
