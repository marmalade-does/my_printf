#include "ft_printf_bonus.h"

int	put_unbr(unsigned int n, int *len)
{
	if (n >= 10)
	{
		if (put_unbr(n / 10, len) == -1)
			return (-1);
	}
	if (put_char(n % 10 + '0', len) == -1)
		return (-1);
	return (0);
}

void	set_num_fmt(t_fmt *f, int digs)
{
	int	sign_len;

	sign_len = (f->sign != 0);
	if (f->fl & F_DOT)
	{
		f->zpad = f->prec - digs;
		if (f->zpad < 0)
			f->zpad = 0;
	}
	else if ((f->fl & F_ZERO) && !(f->fl & F_DASH))
	{
		f->zpad = f->w - digs - sign_len;
		if (f->zpad < 0)
			f->zpad = 0;
	}
	else
		f->zpad = 0;
	f->pad = f->w - digs - f->zpad - sign_len;
	if (f->pad < 0)
		f->pad = 0;
}

int	write_num(t_fmt *f, unsigned int val, int digs, int *len)
{
	if (!(f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	if (f->sign)
		if (put_char(f->sign, len) == -1)
			return (-1);
	if (f->zpad > 0)
		if (put_nchar('0', f->zpad, len) == -1)
			return (-1);
	if (digs > 0)
		if (put_unbr(val, len) == -1)
			return (-1);
	if ((f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	return (0);
}

int	fmt_int(t_fmt *f, int n, int *len)
{
	unsigned int	val;
	int				digs;

	if (n < 0)
	{
		val = -(unsigned int)n;
		f->sign = '-';
	}
	else
	{
		val = (unsigned int)n;
		if (f->fl & F_PLUS)
			f->sign = '+';
		else if (f->fl & F_SPC)
			f->sign = ' ';
	}
	digs = unum_len(val);
	if ((f->fl & F_DOT) && !f->prec && !n)
		digs = 0;
	set_num_fmt(f, digs);
	return (write_num(f, val, digs, len));
}

int	fmt_uint(t_fmt *f, unsigned int n, int *len)
{
	int	digs;

	f->sign = 0;
	digs = unum_len(n);
	if ((f->fl & F_DOT) && !f->prec && !n)
		digs = 0;
	set_num_fmt(f, digs);
	return (write_num(f, n, digs, len));
}
