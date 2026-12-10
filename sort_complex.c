/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/10 12:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/10 12:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** LSD radix sort in base 2 on the indexes (0 .. n-1).
** For each bit: bit 0 goes to b (pb), bit 1 stays in a (ra),
** then everything comes back (pa). Repeats for every bit.
*/
void	sort_complex(t_ps *ps)
{
	int	size;
	int	bit;
	int	i;

	size = ps->size_a;
	bit = 0;
	while (((size - 1) >> bit) > 0 && !is_sorted(ps->a, ps->size_a))
	{
		i = 0;
		while (i++ < size)
		{
			if ((ps->a->index >> bit) & 1)
				do_op(ps, RA);
			else
				do_op(ps, PB);
		}
		while (ps->size_b > 0)
			do_op(ps, PA);
		bit++;
	}
}
