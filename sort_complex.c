/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:00:00 by csimoes           #+#    #+#             */
/*   Updated: 2026/12/14 17:44:22 by csimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Phase 1: sends to b every index below k (all but the 3
** largest). The 3 largest stay in a (ra).
*/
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

/*
** One radix pass on b for one bit: bit 1 goes to a (pa), bit 0
** stays in b (rb). If it is not the last bit, the ones sent to a
** come back to b (pb), above the bit 0 ones.
*/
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

/*
** LSD radix sort in base 2 on the indexes, done in b.
** The 3 largest stay in a and are sorted with sort_small.
** b ends decreasing (big on top), so pa all builds a sorted.
*/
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
