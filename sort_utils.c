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
** Gira a pilha (a ou b) pelo caminho mais curto ate o no com esse
** indice ficar no topo. Metade de cima: ra/rb. Metade de baixo: rra/rrb.
** in_b vale 0 ou 1: RA + 1 = RB e RRA + 1 = RRB (ordem do enum).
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
** Ordena 2 ou 3 elementos em A com no maximo 2 operacoes:
** leva o maior para baixo e depois troca os dois de cima se preciso.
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
