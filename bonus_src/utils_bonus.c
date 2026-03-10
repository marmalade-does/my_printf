#include "ft_printf_bonus.h"

int	put_char(char c, int *len)
{
	if (write(1, &c, 1) == -1)
		return (-1);
	(*len)++;
	return (0);
}

int	put_nchar(char c, int n, int *len)
{
	while (n > 0)
	{
		if (put_char(c, len) == -1)
			return (-1);
		n--;
	}
	return (0);
}

int	unum_len(unsigned int n)
{
	int	len;

	len = 1;
	while (n >= 10)
	{
		n /= 10;
		len++;
	}
	return (len);
}

int	hex_len(size_t n)
{
	int	len;

	len = 1;
	while (n >= 16)
	{
		n /= 16;
		len++;
	}
	return (len);
}

int	rec_ptr(size_t ptr, int *len)
{
	const char	*hex = "0123456789abcdef";

	if (ptr >= 16)
	{
		if (rec_ptr(ptr / 16, len) == -1)
			return (-1);
	}
	if (put_char(hex[ptr % 16], len) == -1)
		return (-1);
	return (0);
}
