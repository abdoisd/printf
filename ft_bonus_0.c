/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_0.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 22:32:59 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/31 22:33:03 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	function_04(int outputlen, int nbr_one, char iflag)
{
	int	res;

	res = 0;
	if (nbr_one > outputlen)
	{
		res = nbr_one;
		if (iflag == 'h' && nbr_one == outputlen + 1)
			res++;
	}
	else
	{
		res = outputlen;
		if (iflag == 's' || iflag == 'p')
			res++;
		if (iflag == 'h')
			res += 2;
	}
	return (res);
}

void	function_031(char *iflag, int *i)
{
	ft_putchar('-');
	*iflag = 'n';
	*i = 1;
}

void	function_032(char iflag, int *how_many_zeros, char frmt_spc)
{
	if (iflag == 'p' || iflag == 's')
	{
		if (iflag == 'p')
			ft_putchar('+');
		if (iflag == 's')
			ft_putchar(' ');
		*how_many_zeros = *how_many_zeros - 1;
	}
	if (iflag == 'h')
	{
		if (frmt_spc == 'x')
			write(1, "0x", 2);
		if (frmt_spc == 'X')
			write(1, "0X", 2);
		*how_many_zeros = *how_many_zeros - 2;
	}
}

int	function_02(char frmt_spc, int nbr_one, va_list args, char iflag)
{
	int		how_many_zeros;
	char	*output;
	int		outputlen;
	int		i;

	i = 0;
	output = output_to_str(frmt_spc, args, &iflag);
	outputlen = ft_strlen(output);
	how_many_zeros = nbr_one - outputlen;
	if ((frmt_spc == 'd' || frmt_spc == 'i') && output[0] == '-')
		function_031(&iflag, &i);
	else
		function_032(iflag, &how_many_zeros, frmt_spc);
	if (how_many_zeros < 0)
		how_many_zeros = 0;
	while (how_many_zeros--)
		ft_putchar('0');
	write(1, output + i, outputlen - i);
	free(output);
	if (nbr_one >= outputlen + 2)
		return (nbr_one);
	return (function_04(outputlen, nbr_one, iflag));
}

int	function_0(char frmt_spc, t_nbrs nbrs, va_list args, char iflag)
{
	int	res;

	res = 0;
	if (frmt_spc == '%')
		res = function_0p(nbrs.nbr_one);
	else
	{
		if (nbrs.nbr_two != -1)
			res = function_fw(frmt_spc, nbrs, args, iflag);
		else
		{
			if (iflag == 'n' && !(frmt_spc == 'd' || frmt_spc == 'i'))
			{
				nbrs.nbr_two = -2;
				res = function_fw(frmt_spc, nbrs, args, iflag);
			}
			else
				res = function_02(frmt_spc, nbrs.nbr_one, args, iflag);
		}
	}
	return (res);
}
