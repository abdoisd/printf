/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_dot3.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 13:32:46 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/30 13:32:49 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

char	*function_dot_cp(va_list args, char format_specifier)
{
	char	*res;

	res = malloc(2);
	if (res == NULL)
		return (NULL);
	if (format_specifier == 'c')
		res[0] = va_arg(args, int);
	else
		res[0] = '%';
	res[1] = 0;
	return (res);
}

int	function_dot_alone_h(char frmt_spc, char iflag)
{
	if (iflag == 's')
	{
		write(1, " ", 1);
		return (1);
	}
	if (iflag == 'p')
	{
		write(1, "+", 1);
		return (1);
	}
	if (iflag == 'h' && frmt_spc == 'x')
	{
		write(1, "0x", 2);
		return (2);
	}
	if (iflag == 'h' && frmt_spc == 'X')
	{
		write(1, "0X", 2);
		return (2);
	}
	return (0);
}

int	function_dot_alone(t_nbrs nbrs, char frmt_spc, va_list args, char ifl)
{
	char	*output;
	int		reslen;
	int		res;

	res = 0;
	output = function_dot(nbrs.nbr_one, frmt_spc, args, &ifl);
	if (!((frmt_spc == 'd' || frmt_spc == 'i') && output[0] == '-'))
		res += function_dot_alone_h(frmt_spc, ifl);
	reslen = ft_strlen(output);
	res += reslen;
	write(1, output, reslen);
	free(output);
	return (res);
}

char	*fun_dot_diu_h2(long *integer, int nbr_aftr_dt, int *m, int *intlen)
{
	char	*res;

	if (*integer < 0)
	{
		res = function_dot_diu_h(nbr_aftr_dt, m, integer, intlen);
		res[0] = '-';
	}
	else
		res = malloc(nbr_aftr_dt + 1);
	if (res == NULL)
		return (NULL);
	return (res);
}
