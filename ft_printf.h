/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 11:48:56 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/10/30 11:48:59 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_nbrs
{
	int	nbr_one;
	int	nbr_two;
}				t_nbrs;

int		ft_strlen(const char *str);
int		ft_strlcpy(char *dst, const char *src, int dstsize);
int		ft_intlen(long ln);
void	*ft_memset(void *ptr, int value, int n);
char	*ft_itoa(long n);
int		ft_strlcat(char *dst, const char *src, int dstsize);
char	*function_dot_diu_h(int nbr_aftr_dt, int *m, long *intgr, int *intlen);
char	*function_dot(int n_a_d, char frmt_spc, va_list args, char *iflag);
char	*f_dot_xx(va_list args, int nbr_after_dot, char frmt_spc, char *iflag);
char	*function_dot_dixx0(int nbr_after_dot, char *iflag);
char	*function_dot_cp(va_list args, char format_specifier);
int		bonus_main_function(const char *format_p, va_list args);
int		ft_putchar(char c);
int		char_in_set(char c, char *set);
int		ft_printf(const char *s, ...);
int		ft_isdigit(char c);
int		function_dot_alone(t_nbrs nbrs, char frmt_spc, va_list args, char ifl);
int		function_fw(char frmt_spc, t_nbrs nbrs, va_list args, char iflag);
char	*output_to_str_xx(char frmt_spc, unsigned int uinteger, char *iflag);
char	*output_to_str_p(unsigned long ul);
void	ft_putstr(char *s);
int		function_0(char frmt_spc, t_nbrs nbrs, va_list args, char iflag);
char	*output_to_str(char format_specifier, va_list args, char *iflag);
int		function_m(char frmt_spc, t_nbrs nbrs, va_list args, char iflag);
int		function_fw_h1_0(int how_many_spaces);
char	*function_fw_h3(int cmb, char frmt_spc, va_list args, char *iflag);
char	*fun_dot_diu_h2(long *integer, int nbr_aftr_dt, int *m, int *intlen);
int		function_fw_h4(int nbr_after_fw, va_list args);
int		function_m_h2(va_list args, int nbr_one);
int		main_function_h(int res, char frmt_spc, int outputlen, char *output);
int		function_0p(int nbr_one);
void	ft_printf2_init(char *iflag, int *i, int *res);

#endif
