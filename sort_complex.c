/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:00:00 by csimoes           #+#    #+#             */
/*   Updated: 2026/12/14 21:21:22 by csimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Sends the k smallest numbers to b.
// The rest stay in a (we rotate past them)
static void	push_smalls(t_ps *ps, int k)
{
	while (ps->size_b < k)
	{
		if (ps->a->index < k)
			do_op(ps, PB);
		else
			do_op(ps, RA);
	}
}

// Handles one binary digit (position bit) of every number in b
// Digit 1 goes to a, digit 0 to the bottom of b
// Unless it is the last pass, the 1s then go back to b
static void	radix_pass(t_ps *ps, int bit, int last)
{
	int	i;

	i = ps->size_b;
	while (i > 0)
	{
		if ((ps->b->index >> bit) & 1)
			do_op(ps, PA);
		else
			do_op(ps, RB);
		i--;
	}
	while (!last && ps->size_a > 3)
		do_op(ps, PB);
}

// Sorts the numbers one binary digit at a time,
// starting from the lowest, calling radix_pass for each.
// The 3 biggest stay in a, the rest are sorted in b.
void	sort_complex(t_ps *ps)
{
	int	k;
	int	bit;

	k = ps->size_a - 3;
	push_smalls(ps, k);
	sort_small(ps);
	bit = 0;
	while (k > 1 && ((k - 1) >> bit) > 0)
	{
		radix_pass(ps, bit, ((k - 1) >> (bit + 1)) == 0);
		bit++;
	}
	while (ps->size_b > 0)
		do_op(ps, PA);
}
