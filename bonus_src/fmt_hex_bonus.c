#include "ft_printf_bonus.h"

int	put_hex(unsigned int n, int up, int *len)
{
	const char	*hex;

	if (up)
		hex = "0123456789ABCDEF";
	else
		hex = "0123456789abcdef";
	if (n >= 16)
	{
		if (put_hex(n / 16, up, len) == -1)
			return (-1);
	}
	if (put_char(hex[n % 16], len) == -1)
		return (-1);
	return (0);
}

void	set_hex_fmt(t_fmt *f, int digs, int plen)
{
	if (f->fl & F_DOT)
	{
		f->zpad = f->prec - digs;
		if (f->zpad < 0)
			f->zpad = 0;
	}
	else if ((f->fl & F_ZERO) && !(f->fl & F_DASH))
	{
		f->zpad = f->w - digs - plen;
		if (f->zpad < 0)
			f->zpad = 0;
	}
	else
		f->zpad = 0;
	f->pad = f->w - digs - f->zpad - plen;
	if (f->pad < 0)
		f->pad = 0;
}

int	write_hex(t_fmt *f, unsigned int n, int *len, int up)
{
	if (!(f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	if ((f->fl & F_HASH) && n != 0 && !up)
		if (put_str_n("0x", 2, len) == -1)
			return (-1);
	if ((f->fl & F_HASH) && n != 0 && up)
		if (put_str_n("0X", 2, len) == -1)
			return (-1);
	if (f->zpad > 0)
		if (put_nchar('0', f->zpad, len) == -1)
			return (-1);
	if (n || !(f->fl & F_DOT) || f->prec)
		if (put_hex(n, up, len) == -1)
			return (-1);
	if ((f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	return (0);
}

int	fmt_hex(t_fmt *f, unsigned int n, int *len, int up)
{
	int	digs;
	int	plen;

	digs = hex_len(n);
	if ((f->fl & F_DOT) && !f->prec && !n)
		digs = 0;
	plen = 0;
	if ((f->fl & F_HASH) && n != 0)
		plen = 2;
	set_hex_fmt(f, digs, plen);
	return (write_hex(f, n, len, up));
}

int	fmt_ptr(t_fmt *f, size_t ptr, int *len)
{
	int	digs;
	int	content;

	if (ptr == 0)
		return (fmt_str(f, "(nil)", len));
	digs = hex_len(ptr);
	content = 2 + digs;
	f->pad = f->w - content;
	if (f->pad < 0)
		f->pad = 0;
	if (!(f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	if (put_str_n("0x", 2, len) == -1)
		return (-1);
	if (rec_ptr(ptr, len) == -1)
		return (-1);
	if ((f->fl & F_DASH) && f->pad > 0)
		if (put_nchar(' ', f->pad, len) == -1)
			return (-1);
	return (0);
}
