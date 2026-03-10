#include "ft_printf_bonus.h"

void	init_fmt(t_fmt *f)
{
	f->fl = 0;
	f->w = 0;
	f->prec = 0;
	f->pad = 0;
	f->zpad = 0;
	f->sign = 0;
}

void	parse_flags(const char *s, int *i, t_fmt *f)
{
	while (s[*i])
	{
		if (s[*i] == '-')
			f->fl |= F_DASH;
		else if (s[*i] == '0')
			f->fl |= F_ZERO;
		else if (s[*i] == '#')
			f->fl |= F_HASH;
		else if (s[*i] == '+')
			f->fl |= F_PLUS;
		else if (s[*i] == ' ')
			f->fl |= F_SPC;
		else
			return ;
		(*i)++;
	}
}

void	parse_width(const char *s, int *i, t_fmt *f)
{
	while (s[*i] >= '0' && s[*i] <= '9')
	{
		f->w = f->w * 10 + (s[*i] - '0');
		(*i)++;
	}
}

void	parse_prec(const char *s, int *i, t_fmt *f)
{
	if (s[*i] != '.')
		return ;
	f->fl |= F_DOT;
	(*i)++;
	while (s[*i] >= '0' && s[*i] <= '9')
	{
		f->prec = f->prec * 10 + (s[*i] - '0');
		(*i)++;
	}
}
