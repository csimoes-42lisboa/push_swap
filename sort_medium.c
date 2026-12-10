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

static int	int_sqrt(int n)
{
	int	r;

	r = 0;
	while ((r + 1) * (r + 1) <= n)
		r++;
	return (r);
}

/*
** Fase 1: manda A inteira para B em chunks (faixas de indices).
** size_b = quantos ja foram mandados. Aceita indices ate
** size_b + range. Os menores (<= size_b) vao para o fundo de B (rb),
** assim B fica grosseiramente decrescente: grandes em cima.
*/
static void	push_chunks(t_ps *ps, int range)
{
	while (ps->size_a > 0)
	{
		if (ps->a->index <= ps->size_b)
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
** Fase 2: o maior de B e sempre o indice size_b - 1.
** Leva ele ao topo de B e devolve para A (pa). A fica crescente.
*/
void	sort_medium(t_ps *ps)
{
	push_chunks(ps, int_sqrt(ps->size_a) * 3 / 2);
	while (ps->size_b > 0)
	{
		bring_to_top(ps, ps->size_b - 1, 1);
		do_op(ps, PA);
	}
}
