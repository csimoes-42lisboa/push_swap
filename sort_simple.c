/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/10 12:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/10 12:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Selection sort: while a has more than 3 elements and is not
** sorted, brings the smallest of a to the top and sends it to b.
** The smallest left in a is always index size_b (0 .. size_b - 1
** are already in b). Then sorts the last 3 and brings b back.
*/
void	sort_simple(t_ps *ps)
{
	while (ps->size_a > 3 && !is_sorted(ps->a, ps->size_a))
	{
		bring_to_top(ps, ps->size_b, 0);
		do_op(ps, PB);
	}
	sort_small(ps);
	while (ps->size_b > 0)
		do_op(ps, PA);
}
