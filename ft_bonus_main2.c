/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_main2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 15:25:53 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/31 15:25:56 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_isdigit(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	main_function_h(int res, char frmt_spc, int outputlen, char *output)
{
	res += write(1, output, outputlen);
	if (frmt_spc == 'c')
		res = 1;
	if (frmt_spc != 's')
		free(output);
	return (res);
}

int	function_0p(int nbr_one)
{
	int	res;

	res = nbr_one;
	if (nbr_one == 0)
		res = 1;
	nbr_one--;
	while (nbr_one > 0)
	{
		ft_putchar('0');
		nbr_one--;
	}
	ft_putchar('%');
	return (res);
}

void	ft_printf2_init(char *iflag, int *i, int *res)
{
	*iflag = 'n';
	*i = 0;
	*res = 0;
}
