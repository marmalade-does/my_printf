#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <unistd.h>
# include <stdarg.h>
# include <stddef.h>

# define F_DASH  1
# define F_ZERO  2
# define F_DOT   4
# define F_HASH  8
# define F_PLUS  16
# define F_SPC   32

typedef struct s_fmt
{
	int		fl;
	int		w;
	int		prec;
	int		pad;
	int		zpad;
	char	sign;
}				t_fmt;

// ft_printf_bonus.c
int		ft_printf(const char *str, ...);
int		handle_fmt(const char *s, int *i, va_list *ap, int *len);

// parse_format_bonus.c
void	init_fmt(t_fmt *f);
void	parse_flags(const char *s, int *i, t_fmt *f);
void	parse_width(const char *s, int *i, t_fmt *f);
void	parse_prec(const char *s, int *i, t_fmt *f);

// fmt_str_bonus.c
int		fmt_char(t_fmt *f, int c, int *len);
int		fmt_str(t_fmt *f, const char *s, int *len);
int		put_str_n(const char *s, int n, int *len);

// fmt_num_bonus.c
int		fmt_int(t_fmt *f, int n, int *len);
int		fmt_uint(t_fmt *f, unsigned int n, int *len);
void	set_num_fmt(t_fmt *f, int digs);
int		write_num(t_fmt *f, unsigned int val, int digs, int *len);
int		put_unbr(unsigned int n, int *len);

// fmt_hex_bonus.c
int		fmt_hex(t_fmt *f, unsigned int n, int *len, int up);
int		fmt_ptr(t_fmt *f, size_t ptr, int *len);
void	set_hex_fmt(t_fmt *f, int digs, int plen);
int		write_hex(t_fmt *f, unsigned int n, int *len, int up);
int		put_hex(unsigned int n, int up, int *len);

// utils_bonus.c
int		put_char(char c, int *len);
int		put_nchar(char c, int n, int *len);
int		unum_len(unsigned int n);
int		hex_len(size_t n);
int		rec_ptr(size_t ptr, int *len);

#endif
