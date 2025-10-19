/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_main.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 13:03:43 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/31 13:03:49 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	get_nbr(const char *str, int *iter)
{
	int	res;
	int	i;

	i = 0;
	res = 0;
	while (str[i] && ft_isdigit(str[i]))
	{
		res = (res * 10) + (str[i] - 48);
		i++;
		*iter = *iter + 1;
	}
	return (res);
}

void	check_initial_flags(char first_c, int *i, char *iflag)
{
	if (*iflag == 'n')
	{
		if (first_c == ' ')
		{
			*iflag = 's';
			*i = *i + 1;
		}
		else if (first_c == '+')
		{
			*iflag = 'p';
			*i = *i + 1;
		}
		else if (first_c == '#')
		{
			*iflag = 'h';
			*i = *i + 1;
		}
	}
}

char	check_flag(const char *str, int *i, int *nbr_one, char *iflag)
{
	char	first_flag;

	first_flag = 'n';
	if (str[*i] == '0')
	{
		first_flag = '0';
		while (str[*i] == first_flag)
			*i = *i + 1;
		check_initial_flags(str[*i], i, iflag);
		*nbr_one = get_nbr(str + *i, i);
	}
	else if (str[*i] == '-')
	{
		first_flag = '-';
		while (str[*i] == first_flag)
			*i = *i + 1;
		check_initial_flags(str[*i], i, iflag);
		*nbr_one = get_nbr(str + *i, i);
	}
	else if (ft_isdigit(str[*i]))
	{
		first_flag = 'f';
		*nbr_one = get_nbr(str + *i, i);
	}
	return (first_flag);
}

char	str_analyser(const char *str, t_nbrs *nbrs, char *iflag, char *frmt_spc)
{
	int		i;
	char	first_flag;

	i = 0;
	check_initial_flags(str[i], &i, &(*iflag));
	(*nbrs).nbr_one = -1;
	(*nbrs).nbr_two = -1;
	first_flag = check_flag(str, &i, &((*nbrs).nbr_one), &(*iflag));
	if (str[i] == '.')
	{
		i++;
		if ((*nbrs).nbr_one == -1)
		{
			(*nbrs).nbr_one = get_nbr(str + i, &i);
			first_flag = '.';
		}
		else
			(*nbrs).nbr_two = get_nbr(str + i, &i);
	}
	*frmt_spc = str[i];
	return (first_flag);
}

int	bonus_main_function(const char *format_p, va_list args)
{
	char	first_flag;
	char	format_specifier;
	t_nbrs	nbrs;
	char	iflag;

	iflag = 'n';
	first_flag = str_analyser(format_p, &nbrs, &iflag, &format_specifier);
	if (first_flag == 'f')
		return (function_fw(format_specifier, nbrs, args, iflag));
	if (first_flag == '.')
		return (function_dot_alone(nbrs, format_specifier, args, iflag));
	if (first_flag == '0')
		return (function_0(format_specifier, nbrs, args, iflag));
	if (first_flag == '-')
		return (function_m(format_specifier, nbrs, args, iflag));
	return (0);
}
