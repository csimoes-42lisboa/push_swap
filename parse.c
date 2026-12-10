/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/08 18:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/08 18:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Returns 1 if the two strings are equal, 0 otherwise.
*/
static int	str_eq(const char *a, const char *b)
{
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	return (*a == *b);
}

/*
** If s is a known flag, applies it and returns 1.
** Otherwise returns 0 (s must then be a list of numbers).
*/
static int	set_flag(t_ps *ps, const char *s)
{
	if (str_eq(s, "--simple"))
		ps->strategy = SIMPLE;
	else if (str_eq(s, "--medium"))
		ps->strategy = MEDIUM;
	else if (str_eq(s, "--complex"))
		ps->strategy = COMPLEX;
	else if (str_eq(s, "--adaptive"))
		ps->strategy = ADAPTIVE;
	else if (str_eq(s, "--bench"))
		ps->bench = 1;
	else
		return (0);
	return (1);
}

/*
** Reads one integer (optional sign + digits) from *str.
** Fails on non-digits or int overflow. Moves *str past the number.
*/
static int	read_int(const char **str, int *out)
{
	const char	*s;
	long		n;
	int			sign;

	s = *str;
	sign = 1;
	if (*s == '-')
		sign = -1;
	if (*s == '-' || *s == '+')
		s++;
	if (*s < '0' || *s > '9')
		return (0);
	n = 0;
	while (*s >= '0' && *s <= '9')
	{
		n = n * 10 + (*s++ - '0');
		if (n - (sign < 0) > INT_MAX)
			return (0);
	}
	if (*s && *s != ' ')
		return (0);
	*out = (int)(n * sign);
	*str = s;
	return (1);
}

/*
** Reads every space-separated number of s into stack a.
** Returns 0 on error or if s has no number at all.
*/
static int	parse_str(t_ps *ps, const char *s)
{
	int	value;
	int	found;

	found = 0;
	while (*s)
	{
		while (*s == ' ')
			s++;
		if (!*s)
			break ;
		if (!read_int(&s, &value) || !stack_add(ps, value))
			return (0);
		found = 1;
	}
	return (found);
}

/*
** Goes through argv: each argument is a flag or numbers.
** Returns 0 on the first invalid argument.
*/
int	parse_args(t_ps *ps, int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (!set_flag(ps, argv[i]) && !parse_str(ps, argv[i]))
			return (0);
		i++;
	}
	return (1);
}
