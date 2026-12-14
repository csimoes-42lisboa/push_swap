/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:00:00 by csimoes           #+#    #+#             */
/*   Updated: 2026/12/14 16:01:42 by csimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Returns the integer square root of n rounded down.
static int	int_sqrt(int n)
{
	int	r;

	r = 0;
	while ((r + 1) * (r + 1) <= n)
		r++;
	return (r);
}

// Moves numbers from a to b in groups (chunks) of similar size.
// Small numbers go to the bottom of b, the current group to the top.
// The 3 biggest and the numbers not in the group yet stay in a.
static void	push_chunks(t_ps *ps, int range, int big)
{
	while (ps->size_a > 3)
	{
		if (ps->a->index >= big)
			do_op(ps, RA);
		else if (ps->a->index <= ps->size_b)
		{
			do_op(ps, PB);
			do_op(ps, RB);
		}
		else if (ps->a->index <= ps->size_b + range)
			do_op(ps, PB);
		else
			do_op(ps, RA);
	}
}

// Chunk sort: sends most numbers from a to b with push_chunks, then sorts
// the 3 biggest left in a and brings the biggest of b back, one by one.
void	sort_medium(t_ps *ps)
{
	push_chunks(ps, int_sqrt(ps->size_a) * 3 / 2, ps->size_a - 3);
	sort_small(ps);
	while (ps->size_b > 0)
	{
		bring_to_top(ps, ps->size_b - 1, 1);
		do_op(ps, PA);
	}
}
