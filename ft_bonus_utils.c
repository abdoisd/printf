/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bonus_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 11:48:05 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/30 11:48:08 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_strlen(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_strlcpy(char *dst, const char *src, int dstsize)
{
	int	i;
	int	srclen;

	srclen = 0;
	while (src[srclen])
		srclen++;
	i = 0;
	if (dstsize == 0)
		return (srclen);
	while ((i < srclen) && (i < dstsize - 1))
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (srclen);
}

int	ft_intlen(long ln)
{
	int	res;

	if (ln == 0)
		return (1);
	res = 0;
	if (ln < 0)
	{
		res++;
		ln = -ln;
	}
	while (ln > 0)
	{
		res++;
		ln /= 10;
	}
	return (res);
}

void	*ft_memset(void *ptr, int value, int n)
{
	int		i;
	void	*temp_ptr;

	temp_ptr = ptr;
	i = 0;
	while (i < n)
	{
		*(unsigned char *)temp_ptr = value;
		i++;
		temp_ptr++;
	}
	return (ptr);
}

char	*ft_itoa(long n)
{
	char	*res;
	int		intlen;

	intlen = ft_intlen(n);
	res = malloc(intlen + 1);
	if (res == NULL)
		return (NULL);
	res[intlen] = 0;
	if (n == 0)
		res[0] = '0';
	if (n < 0)
	{
		res[0] = '-';
		n = -n;
	}
	while (n > 0)
	{
		res[--intlen] = (n % 10) + 48;
		n = n / 10;
	}
	return (res);
}
