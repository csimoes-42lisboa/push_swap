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
** Radix sort LSD em base 2 sobre os indices (0 .. n-1).
** Para cada bit: quem tem o bit 0 vai para B (pb), quem tem 1 fica
** em A (ra). Depois volta tudo (pa). Repete para cada bit.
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
