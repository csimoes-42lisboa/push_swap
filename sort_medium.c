/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/10 12:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/10 12:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Returns the integer square root of n (rounded down).
*/
static int	int_sqrt(int n)
{
	int	r;

	r = 0;
	while ((r + 1) * (r + 1) <= n)
		r++;
	return (r);
}

/*
** Phase 1: sends a to b in chunks (ranges of indexes), except the
** 3 largest (index >= big), which always stay in a (ra).
** Accepts indexes up to size_b + range. The smaller ones
** (<= size_b) go to the bottom of b (rb), so b ends roughly
** decreasing: big ones on top.
*/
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

/*
** Chunk sort. Phase 2: the 3 largest left in a are sorted with
** sort_small. Phase 3: the largest in b is always index
** size_b - 1. Brings it to the top of b and sends it to a (pa).
*/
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
