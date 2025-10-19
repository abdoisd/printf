/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_dot.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 11:44:15 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/30 11:44:34 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

char	*function_dot_s(va_list args, int nbr_after_dot)
{
	char	*str;
	int		strlen;
	int		reslen;
	char	*res;

	str = va_arg(args, char *);
	if (str == NULL)
		str = "(null)";
	strlen = ft_strlen(str);
	if (nbr_after_dot < strlen)
		reslen = nbr_after_dot;
	else
		reslen = strlen;
	res = malloc(reslen + 1);
	if (res == NULL)
		return (NULL);
	ft_strlcpy(res, str, reslen + 1);
	return (res);
}

long	function_dot_diu_l(char format_specifier, va_list args)
{
	unsigned int	uinteger;
	long			integer;
	long			res;

	if (format_specifier == 'd' || format_specifier == 'i')
	{
		integer = va_arg(args, int);
		res = integer;
	}
	else
	{
		uinteger = va_arg(args, unsigned int);
		res = uinteger;
	}
	return (res);
}

char	*function_dot_dixx0(int nbr_after_dot, char *iflag)
{
	char	*res;

	if (*iflag == 'h')
		*iflag = 'n';
	if (nbr_after_dot == 0)
	{
		res = malloc(1);
		if (res == NULL)
			return (NULL);
		res[0] = 0;
		return (res);
	}
	res = malloc(nbr_after_dot + 1);
	if (res == NULL)
		return (NULL);
	ft_memset(res, '0', nbr_after_dot);
	res[nbr_after_dot] = 0;
	return (res);
}

char	*function_dot_diu(va_list args, int n_a_d, char frm_sp, char *iflag)
{
	long	integer;
	int		intlen;
	char	*res;
	int		m;
	char	*temp;

	m = 0;
	integer = function_dot_diu_l(frm_sp, args);
	if (integer == 0)
		return (function_dot_dixx0(n_a_d, iflag));
	intlen = ft_intlen(integer);
	if (integer < 0 && *iflag == 'p')
		*iflag = 'n';
	if (intlen > n_a_d)
		return (ft_itoa(integer));
	res = fun_dot_diu_h2(&integer, n_a_d, &m, &intlen);
	ft_memset(res + m, '0', n_a_d - intlen);
	res[n_a_d - intlen + m] = 0;
	temp = ft_itoa(integer);
	ft_strlcat(res, temp, n_a_d + 1 + m);
	free(temp);
	return (res);
}

char	*function_dot(int n_a_d, char frmt_spc, va_list args, char *iflag)
{
	char	*res;

	if (frmt_spc == 's')
		res = function_dot_s(args, n_a_d);
	if (frmt_spc == 'd' || frmt_spc == 'i' || frmt_spc == 'u')
		res = function_dot_diu(args, n_a_d, frmt_spc, iflag);
	if (frmt_spc == 'x' || frmt_spc == 'X')
		res = f_dot_xx(args, n_a_d, frmt_spc, iflag);
	if (frmt_spc == 'c' || frmt_spc == '%')
		res = function_dot_cp(args, frmt_spc);
	if (frmt_spc == 'p')
		res = output_to_str(frmt_spc, args, iflag);
	return (res);
}
