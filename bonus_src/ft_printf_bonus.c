#include "ft_printf_bonus.h"

static int	dispatch(char c, t_fmt *f, va_list *ap, int *len)
{
	if (c == 'c')
		return (fmt_char(f, va_arg(*ap, int), len));
	else if (c == 's')
		return (fmt_str(f, va_arg(*ap, char *), len));
	else if (c == 'd' || c == 'i')
		return (fmt_int(f, va_arg(*ap, int), len));
	else if (c == 'u')
		return (fmt_uint(f, va_arg(*ap, unsigned int), len));
	else if (c == 'x')
		return (fmt_hex(f, va_arg(*ap, unsigned int), len, 0));
	else if (c == 'X')
		return (fmt_hex(f, va_arg(*ap, unsigned int), len, 1));
	else if (c == 'p')
		return (fmt_ptr(f, (size_t)va_arg(*ap, void *), len));
	else if (c == '%')
		return (fmt_char(f, '%', len));
	return (put_char(c, len));
}

int	handle_fmt(const char *s, int *i, va_list *ap, int *len)
{
	t_fmt	f;

	init_fmt(&f);
	parse_flags(s, i, &f);
	parse_width(s, i, &f);
	parse_prec(s, i, &f);
	return (dispatch(s[(*i)++], &f, ap, len));
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		i;
	int		len;

	i = 0;
	len = 0;
	va_start(args, str);
	while (str[i])
	{
		if (str[i] == '%')
		{
			i++;
			if (handle_fmt(str, &i, &args, &len) == -1)
				return (-1);
		}
		else
		{
			if (put_char(str[i], &len) == -1)
				return (-1);
			i++;
		}
	}
	va_end(args);
	return (len);
}
