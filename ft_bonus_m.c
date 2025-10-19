/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_m.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/01 13:04:45 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/11/01 13:04:49 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	function_m1(int nbr_one, int outputlen, char iflag)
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

int	function_m_h1(int outputlen, t_nbrs nbrs, char iflag)
{
	int	how_many_spaces;

	how_many_spaces = nbrs.nbr_one - outputlen;
	if (iflag == 's' || iflag == 'p')
		how_many_spaces--;
	if (iflag == 'h')
		how_many_spaces -= 2;
	if (iflag == 's')
		ft_putchar(' ');
	if (iflag == 'p')
		ft_putchar('+');
	return (how_many_spaces);
}

void	function_m_h12(char iflag, char *o_p, char frmt_spc)
{
	if (iflag == 'h' && !(o_p[0] == '0' && o_p[1] == 0) && frmt_spc == 'x')
		write(1, "0x", 2);
	if (iflag == 'h' && !(o_p[0] == '0' && o_p[1] == 0) && frmt_spc == 'X')
		write(1, "0X", 2);
}

void	function_m_h22(char *output, char frmt_spc, int outputlen, int h_m_s)
{
	write(1, output, outputlen);
	if (frmt_spc == 'c' && output[0] == 0)
		h_m_s--;
	if (h_m_s < 0)
		h_m_s = 0;
	while (h_m_s-- > 0)
		ft_putchar(' ');
}

int	function_m(char frmt_spc, t_nbrs nbrs, va_list args, char iflag)
{
	char	*output;
	int		outputlen;
	int		res;
	int		how_many_spaces;

	if (nbrs.nbr_two == -1 && frmt_spc == 'c')
		return (function_m_h2(args, nbrs.nbr_one));
	if (nbrs.nbr_two == -1)
		output = output_to_str(frmt_spc, args, &iflag);
	else
		output = function_dot(nbrs.nbr_two, frmt_spc, args, &iflag);
	if (frmt_spc == 's' && output == NULL)
		output = "(null)";
	outputlen = ft_strlen(output);
	if ((frmt_spc == 'd' || frmt_spc == 'i') && output[0] == '-')
		iflag = 'n';
	res = function_m1(nbrs.nbr_one, outputlen, iflag);
	how_many_spaces = function_m_h1(outputlen, nbrs, iflag);
	function_m_h12(iflag, output, frmt_spc);
	function_m_h22(output, frmt_spc, outputlen, how_many_spaces);
	if (frmt_spc != 's' || nbrs.nbr_two != -1)
		free(output);
	return (res);
}
