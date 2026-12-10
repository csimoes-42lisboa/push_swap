/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/10 12:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/10 12:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Writes the string s to stderr.
*/
static void	put_str(const char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	write(2, s, len);
}

/*
** Writes the non-negative number n to stderr, digit by digit
** (recursion prints the most significant digit first).
*/
static void	put_nbr(long n)
{
	char	c;

	if (n >= 10)
		put_nbr(n / 10);
	c = '0' + n % 10;
	write(2, &c, 1);
}

/*
** Prints the bench line with the strategy name and its
** complexity class. Adaptive shows the class it picked.
*/
static void	put_strategy(t_ps *ps)
{
	put_str("[bench] strategy: ");
	if (ps->adaptive)
		put_str("Adaptive / ");
	else if (ps->strategy == SIMPLE)
		put_str("Simple / ");
	else if (ps->strategy == MEDIUM)
		put_str("Medium / ");
	else
		put_str("Complex / ");
	if (ps->strategy == SIMPLE)
		put_str("O(n^2)\n");
	else if (ps->strategy == MEDIUM)
		put_str("O(n√n)\n");
	else
		put_str("O(n log n)\n");
}

/*
** Prints one bench line with the counters of the operations
** from first to last (names come from OP_NAMES).
*/
static void	put_ops(t_ps *ps, t_op first, t_op last)
{
	char	*name;

	put_str("[bench]");
	while (first <= last)
	{
		name = &OP_NAMES[first * 4];
		write(2, " ", 1);
		write(2, name, 2 + (first >= RRA));
		put_str(": ");
		put_nbr(ps->ops[first]);
		first++;
	}
	put_str("\n");
}

/*
** Prints the --bench report to stderr: disorder (2 decimals),
** strategy, total number of operations and each operation count.
*/
void	print_bench(t_ps *ps)
{
	long	total;
	int		i;

	put_str("[bench] disorder: ");
	put_nbr(ps->disorder / 100);
	put_str(".");
	put_nbr(ps->disorder / 10 % 10);
	put_nbr(ps->disorder % 10);
	put_str("%\n");
	put_strategy(ps);
	total = 0;
	i = 0;
	while (i < OP_COUNT)
		total += ps->ops[i++];
	put_str("[bench] total_ops: ");
	put_nbr(total);
	put_str("\n");
	put_ops(ps, SA, PB);
	put_ops(ps, RA, RRR);
}
