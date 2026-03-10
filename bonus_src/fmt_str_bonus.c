#include "ft_printf_bonus.h"

int	put_str_n(const char *s, int n, int *len)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (put_char(s[i], len) == -1)
			return (-1);
		i++;
	}
	return (0);
}

int	fmt_char(t_fmt *f, int c, int *len)
{
	f->pad = f->w - 1;
	if (f->pad < 0)
		f->pad = 0;
	if (!(f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	if (put_char(c, len) == -1)
		return (-1);
	if ((f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	return (0);
}

int	fmt_str(t_fmt *f, const char *s, int *len)
{
	int	slen;

	if (!s)
		s = "(null)";
	slen = 0;
	while (s[slen])
		slen++;
	if ((f->fl & F_DOT) && f->prec < slen)
		slen = f->prec;
	f->pad = f->w - slen;
	if (f->pad < 0)
		f->pad = 0;
	if (!(f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	if (put_str_n(s, slen, len) == -1)
		return (-1);
	if ((f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	return (0);
}
