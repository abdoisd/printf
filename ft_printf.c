/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 12:58:53 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/31 12:59:00 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	is_format_specifier(char c)
{
	if (c == 'd' || c == 'i' || c == 'u')
		return (1);
	if (c == 'x' || c == 'X' || c == 'c')
		return (1);
	if (c == '%' || c == 'p' || c == 's')
		return (1);
	return (0);
}

char	added_function(const char *format_p, char *iflag)
{
	int	i;

	i = 0;
	while (format_p[i] && !is_format_specifier(format_p[i]))
	{
		if (format_p[i] == ' ')
			*iflag = 's';
		if (format_p[i] == '+')
			*iflag = 'p';
		if (format_p[i] == '#')
			*iflag = 'h';
		if (format_p[i] == '.' || ft_isdigit(format_p[i]) || format_p[i] == '-')
		{
			*iflag = 'n';
			return (0);
		}
		i++;
	}
	return (format_p[i]);
}

int	main_function(char frmt_spc, va_list args, char iflag)
{
	char	*output;
	int		res;
	int		outputlen;

	res = 0;
	if (frmt_spc == 'c')
		return (ft_putchar(va_arg(args, int)));
	output = output_to_str(frmt_spc, args, &iflag);
	if ((frmt_spc == 'd' || frmt_spc == 'i') && output[0] == '-')
		iflag = 'n';
	if (iflag == 's' && frmt_spc != '%')
		res += ft_putchar(' ');
	if (iflag == 'p')
		res += ft_putchar('+');
	if (iflag == 'h' && frmt_spc == 'x')
		res += write(1, "0x", 2);
	if (iflag == 'h' && frmt_spc == 'X')
		res += write(1, "0X", 2);
	if (output == NULL)
		return (write(1, "(null)", 6));
	outputlen = ft_strlen(output);
	return (main_function_h(res, frmt_spc, outputlen, output));
}

int	ft_printf2(const char *s, va_list args)
{
	int		i;
	int		res;
	char	format_specifier;
	char	iflag;

	ft_printf2_init(&iflag, &i, &res);
	while (s[i])
	{
		while (s[i] && s[i] != '%')
			res += ft_putchar(s[i++]);
		if (s[i])
		{
			i++;
			format_specifier = added_function(s + i, &iflag);
			if (format_specifier)
				res += main_function(format_specifier, args, iflag);
			else
				res += bonus_main_function(s + i, args);
			while (s[i] && !is_format_specifier(s[i]))
				i++;
			i++;
		}
	}
	return (res);
}

int	ft_printf(const char *s, ...)
{
	va_list	args;
	int		res;

	if (write(1, 0, 0) < 0)
		return (-1);
	res = 0;
	va_start(args, s);
	res = ft_printf2(s, args);
	va_end(args);
	return (res);
}
