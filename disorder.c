/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:00:00 by csimoes           #+#    #+#             */
/*   Updated: 2026/12/11 17:59:04 by csimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Counts the pairs out of order (mistakes) and the total number of
// pairs (pairs). Use both of them to calculate disorder
void	compute_disorder(t_ps *ps)
{
	t_node	*a;
	t_node	*cmp;
	int		i;
	int		j;

	a = ps->a;
	i = 0;
	while (i < ps->size_a)
	{
		i++;
		cmp = a->next;
		j = i;
		while (j < ps->size_a)
		{
			if (a->value > cmp->value)
				ps->mistakes++;
			cmp = cmp->next;
			j++;
		}
		a = a->next;
	}
	ps->pairs = (long)ps->size_a * (ps->size_a - 1) / 2;
	if (ps->pairs > 0)
		ps->disorder = (ps->mistakes * 10000 + ps->pairs / 2) / ps->pairs;
}
