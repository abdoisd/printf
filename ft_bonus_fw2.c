/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_fw2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 19:39:57 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/31 19:40:01 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_hexlen(unsigned long n)
{
	if (n >= 16)
		return (ft_hexlen(n / 16) + ft_hexlen(n % 16));
	return (1);
}

char	*output_to_str_xx(char frmt_spc, unsigned int uinteger, char *iflag)
{
	int		hexlen;
	char	*res;
	char	*base16u;
	char	*base16l;

	if (*iflag == 'h' && uinteger == 0)
		*iflag = 'n';
	base16l = "0123456789abcdef";
	base16u = "0123456789ABCDEF";
	hexlen = ft_hexlen(uinteger);
	res = malloc(hexlen + 1);
	if (res == NULL)
		return (NULL);
	res[hexlen] = 0;
	while (hexlen--)
	{
		if (frmt_spc == 'x')
			res[hexlen] = base16l[uinteger % 16];
		else
			res[hexlen] = base16u[uinteger % 16];
		uinteger = uinteger / 16;
	}
	return (res);
}

char	*output_to_str_p(unsigned long ul)
{
	int		hexlen;
	char	*res;
	char	*base16;

	base16 = "0123456789abcdef";
	hexlen = ft_hexlen(ul) + 2;
	res = malloc(hexlen + 1);
	if (res == NULL)
		return (NULL);
	res[hexlen] = 0;
	while (hexlen--)
	{
		res[hexlen] = base16[ul % 16];
		ul = ul / 16;
	}
	res[0] = '0';
	res[1] = 'x';
	return (res);
}

void	ft_putstr(char *s)
{
	int	strlen;

	strlen = ft_strlen(s);
	write(1, s, strlen);
}

char	*function_fw_h3(int cmb, char frmt_spc, va_list args, char *iflag)
{
	char	*output;

	if (cmb == -1 || cmb == -2)
		output = output_to_str(frmt_spc, args, iflag);
	else
		output = function_dot(cmb, frmt_spc, args, iflag);
	if (frmt_spc == 's' && output == NULL)
		output = "(null)";
	return (output);
}
