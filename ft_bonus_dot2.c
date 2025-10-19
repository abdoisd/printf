/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_dot2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 11:57:41 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/30 11:57:45 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

char	*function_dot_diu_h(int nbr_aftr_dt, int *m, long *intgr, int *intlen)
{
	char	*res;

	res = malloc(nbr_aftr_dt + 2);
	if (res == NULL)
		return (NULL);
	*m = 1;
	*intlen = (*intlen) - 1;
	*intgr = -(*intgr);
	return (res);
}

int	function_dot_xx_len(unsigned int n)
{
	if (n >= 16)
		return (function_dot_xx_len(n / 16) + function_dot_xx_len(n % 16));
	return (1);
}

char	*function_dot_xx2(int nbr_after_dot, int *reslen, unsigned int uinteger)
{
	char	*res;
	int		hexlen;

	hexlen = function_dot_xx_len(uinteger);
	if (nbr_after_dot > hexlen)
	{
		*reslen = nbr_after_dot;
		res = malloc(*reslen + 1);
		if (res == NULL)
			return (NULL);
		ft_memset(res, '0', nbr_after_dot - hexlen);
	}
	else
	{
		*reslen = hexlen;
		res = malloc(*reslen + 1);
		if (res == NULL)
			return (NULL);
	}
	return (res);
}

char	*f_dt_xx3(char *res, unsigned int uinteger, int reslen, char *base16)
{
	int	hexlen;

	hexlen = function_dot_xx_len(uinteger);
	res[reslen] = 0;
	while (hexlen--)
	{
		res[--reslen] = base16[uinteger % 16];
		uinteger = uinteger / 16;
	}
	return (res);
}

char	*f_dot_xx(va_list args, int nbr_after_dot, char frmt_spc, char *iflag)
{
	unsigned int	ui;
	char			*res;
	int				rl;

	ui = va_arg(args, unsigned int);
	if (ui == 0)
		return (function_dot_dixx0(nbr_after_dot, iflag));
	res = function_dot_xx2(nbr_after_dot, &rl, ui);
	if (frmt_spc == 'x')
		return (f_dt_xx3(res, ui, rl, "0123456789abcdef"));
	return (f_dt_xx3(res, ui, rl, "0123456789ABCDEF"));
}
