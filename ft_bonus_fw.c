/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_fw.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 18:57:41 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/31 18:57:48 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	function_fw_h1(int n_a_fw, char *output, int *h_m_s, char iflag)
{
	int	res;
	int	outputlen;

	res = 0;
	outputlen = ft_strlen(output);
	*h_m_s = n_a_fw - outputlen;
	if (*h_m_s < 0)
		*h_m_s = 0;
	if (n_a_fw > outputlen)
	{
		res = n_a_fw;
		if (iflag == 'h' && n_a_fw == outputlen + 1)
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

char	*output_to_str(char frmt_spc, va_list args, char *iflag)
{
	char	*res;

	if (frmt_spc == 's')
		return (va_arg(args, char *));
	if (frmt_spc == 'c' || frmt_spc == '%')
	{
		res = malloc(2);
		if (res == NULL)
			return (NULL);
		res[0] = '%';
		if (frmt_spc == 'c')
			res[0] = va_arg(args, int);
		res[1] = 0;
		return (res);
	}
	if (frmt_spc == 'd' || frmt_spc == 'i')
		return (ft_itoa(va_arg(args, int)));
	if (frmt_spc == 'u')
		return (ft_itoa(va_arg(args, unsigned int)));
	if (frmt_spc == 'x' || frmt_spc == 'X')
		res = output_to_str_xx(frmt_spc, va_arg(args, unsigned int), iflag);
	if (frmt_spc == 'p')
		res = output_to_str_p(va_arg(args, unsigned long));
	return (res);
}

void	function_fw_h21(int *h_m_s, char *output, char iflag, char frmt_spc)
{
	if (iflag != 'n')
	{
		if (iflag == 'h')
			*h_m_s = *h_m_s - 2;
		else if (output[0] != '-')
			*h_m_s = *h_m_s - 1;
	}
	if (frmt_spc == 'c' && output[0] == '\0')
		*h_m_s = *h_m_s - 1;
}

void	function_fw_h22(char iflag, char *output, char frmt_spc)
{
	if (iflag == 'p' && output[0] != '-')
		ft_putchar('+');
	if (iflag == 's' && output[0] != '-')
		ft_putchar(' ');
	if (iflag == 'h' && frmt_spc == 'x')
		write(1, "0x", 2);
	if (iflag == 'h' && frmt_spc == 'X')
		write(1, "0X", 2);
	ft_putstr(output);
}

int	function_fw(char frmt_spc, t_nbrs nbrs, va_list args, char iflag)
{
	int		how_many_spaces;
	char	*output;
	int		res;
	char	c;

	if (nbrs.nbr_two == -1 && frmt_spc == 'c')
		return (function_fw_h4(nbrs.nbr_one, args));
	res = 0;
	output = function_fw_h3(nbrs.nbr_two, frmt_spc, args, &iflag);
	if ((frmt_spc == 'd' || frmt_spc == 'i') && output[0] == '-')
		iflag = 'n';
	res = function_fw_h1(nbrs.nbr_one, output, &how_many_spaces, iflag);
	function_fw_h21(&how_many_spaces, output, iflag, frmt_spc);
	c = ' ';
	if (nbrs.nbr_two == -2)
		c = '0';
	if (how_many_spaces < 0)
		how_many_spaces = 0;
	while (how_many_spaces--)
		ft_putchar(c);
	function_fw_h22(iflag, output, frmt_spc);
	if (frmt_spc != 's' || nbrs.nbr_two != -1)
		free(output);
	return (res);
}
