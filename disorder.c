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
** ("mistakes") and divides by the number of pairs n(n-1)/2.
** Returns hundredths of a percent: 0 = sorted, 10000 = reversed.
*/
int	compute_disorder(t_node *a, int size)
{
	t_node	*cmp;
	long	mistakes;
	long	pairs;
	int		i;
	int		j;

	if (size < 2)
		return (0);
	mistakes = 0;
	i = 0;
	while (i++ < size)
	{
		cmp = a->next;
		j = i;
		while (j++ < size)
		{
			if (a->value > cmp->value)
				mistakes++;
			cmp = cmp->next;
		}
		a = a->next;
	}
	pairs = (long)size * (size - 1) / 2;
	return ((int)(mistakes * 10000 / pairs));
}
