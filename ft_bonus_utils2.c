/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 12:00:17 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/30 12:00:20 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_strlcat(char *dst, const char *src, int dstsize)
{
	int	i;
	int	j;
	int	res;
	int	srclen;

	srclen = ft_strlen(src);
	if (dstsize == 0)
		return (srclen);
	i = 0;
	while (dst[i])
		i++;
	if (i >= dstsize)
		return (srclen + dstsize);
	res = i + srclen;
	j = 0;
	while (src[j] && (i < dstsize - 1))
	{
		dst[i] = src[j];
		j++;
		i++;
	}
	dst[i] = 0;
	return (res);
}

int	ft_putchar(char c)
{
	write(1, &c, 1);
	return (1);
}

int	char_in_set(char c, char *set)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (c == set[i])
			return (1);
		i++;
	}
	return (0);
}

int	function_fw_h4(int nbr_after_fw, va_list args)
{
	int	how_many_spaces;
	int	res;

	how_many_spaces = nbr_after_fw - 1;
	if (how_many_spaces < 0)
		how_many_spaces = 0;
	res = how_many_spaces + 1;
	while (how_many_spaces--)
		ft_putchar(' ');
	ft_putchar(va_arg(args, int));
	return (res);
}

int	function_m_h2(va_list args, int nbr_one)
{
	char	c;
	int		outputlen;
	int		how_many_spaces;
	int		res;

	c = va_arg(args, int);
	outputlen = 1;
	how_many_spaces = nbr_one - outputlen;
	if (how_many_spaces < 0)
		how_many_spaces = 0;
	ft_putchar(c);
	res = outputlen + how_many_spaces;
	while (how_many_spaces--)
		ft_putchar(' ');
	return (res);
}
