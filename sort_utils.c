/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/10 12:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/10 12:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Rotates stack a (in_b = 0) or b (in_b = 1) the shortest way
** until the node with this index is on top. Upper half: ra/rb,
** lower half: rra/rrb. RA + 1 = RB and RRA + 1 = RRB (enum order).
*/
void	bring_to_top(t_ps *ps, int index, int in_b)
{
	t_node	*node;
	int		size;
	int		pos;

	node = ps->a;
	size = ps->size_a;
	if (in_b)
	{
		node = ps->b;
		size = ps->size_b;
	}
	pos = 0;
	while (node->index != index)
	{
		node = node->next;
		pos++;
	}
	if (pos <= size / 2)
		while (pos-- > 0)
			do_op(ps, RA + in_b);
	else
		while (pos++ < size)
			do_op(ps, RRA + in_b);
}

/*
** Sorts 2 or 3 elements of a with at most 2 operations:
** moves the largest to the bottom, then swaps the top two if needed.
*/
void	sort_small(t_ps *ps)
{
	t_node	*a;

	a = ps->a;
	if (ps->size_a == 3 && a->index > a->next->index
		&& a->index > a->prev->index)
		do_op(ps, RA);
	else if (ps->size_a == 3 && a->next->index > a->prev->index)
		do_op(ps, RRA);
	if (ps->a->index > ps->a->next->index)
		do_op(ps, SA);
}
