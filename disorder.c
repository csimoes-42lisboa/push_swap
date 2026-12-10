/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/10 12:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/10 12:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Counts the pairs (i, j) where i comes before j and a[i] > a[j]
** ("mistakes") and the total number of pairs n(n-1)/2.
** Also stores the disorder rounded to hundredths of a percent
** (0 = sorted, 10000 = reversed), used only for printing.
*/
void	compute_disorder(t_ps *ps)
{
	t_node	*a;
	t_node	*cmp;
	int		i;
	int		j;

	a = ps->a;
	i = 0;
	while (i++ < ps->size_a)
	{
		cmp = a->next;
		j = i;
		while (j++ < ps->size_a)
		{
			if (a->value > cmp->value)
				ps->mistakes++;
			cmp = cmp->next;
		}
		a = a->next;
	}
	ps->pairs = (long)ps->size_a * (ps->size_a - 1) / 2;
	if (ps->pairs > 0)
		ps->disorder = (ps->mistakes * 10000 + ps->pairs / 2) / ps->pairs;
}
