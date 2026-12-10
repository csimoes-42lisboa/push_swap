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
** Selection sort: enquanto A tiver mais de 3 elementos e nao estiver
** ordenada, leva o menor de A ao topo e manda para B.
** O menor que falta em A e sempre o indice igual a size_b
** (ja mandamos 0, 1, ..., size_b - 1).
** Depois ordena os 3 que sobram e devolve tudo de B (pa).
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
