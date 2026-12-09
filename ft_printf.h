/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gprovenz <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 22:35:24 by gprovenz          #+#    #+#             */
/*   Updated: 2026/12/09 22:38:13 by gprovenz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdbool.h>

int		ft_printf(const char *format, ...);
size_t	ft_handle_format(const char *format, va_list *args);
size_t	ft_parse_specifier(char spec, va_list *args);
size_t	ft_putchar(char c);
size_t	ft_putstr(const char *s);
size_t	ft_puthex(unsigned long nbr, bool caps);
size_t	ft_putptr(unsigned long ptr);
size_t	ft_putunbr(unsigned int n);
size_t	ft_putnbr(int n);

#endif
