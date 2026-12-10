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
** Finds where index must go in a: the smallest index of a that is
** greater than it. If there is none (it is the new largest), returns
** the smallest index of a, so it lands just above the minimum.
*/
static int	insert_target(t_node *a, int size, int index)
{
	int	target;
	int	min;

	target = -1;
	min = a->index;
	while (size-- > 0)
	{
		if (a->index > index && (target == -1 || a->index < target))
			target = a->index;
		if (a->index < min)
			min = a->index;
		a = a->next;
	}
	if (target == -1)
		return (min);
	return (target);
}

/*
** Insertion sort: sends everything to b except 3, sorts those 3,
** then inserts each top of b into its place in a: rotates a (shortest
** way) until the next larger number is on top, then pa.
** At the end rotates a until the smallest (index 0) is on top.
*/
void	sort_simple(t_ps *ps)
{
	while (ps->size_a > 3)
		do_op(ps, PB);
	sort_small(ps);
	while (ps->size_b > 0)
	{
		bring_to_top(ps, insert_target(ps->a, ps->size_a, ps->b->index), 0);
		do_op(ps, PA);
	}
	bring_to_top(ps, 0, 0);
}
