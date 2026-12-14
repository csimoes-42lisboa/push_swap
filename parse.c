/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 18:00:00 by csimoes           #+#    #+#             */
/*   Updated: 2026/12/14 13:32:51 by csimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Returns 1 if the two strings are equal, 0 if not.
static int	str_eq(const char *a, const char *b)
{
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	return (*a == *b);
}

// checks for flags and set them in case is found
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

// looks for numbers on str and output them to out and return 1
// in case of error and out of int limits return 0 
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
		n = n * 10 + (*s - '0');
		s++;
		if (n - (sign < 0) > INT_MAX)
			return (0);
	}
	if (*s && *s != ' ')
		return (0);
	*out = (int)(n * sign);
	*str = s;
	return (1);
}

// parse string populating ps list with values found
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

// Parses through argv: checking for flags, numbers and errors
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
