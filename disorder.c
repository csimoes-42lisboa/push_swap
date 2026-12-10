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
** Conta os pares (i, j) com i antes de j e a[i] > a[j] ("erros").
** Devolve erros / total_de_pares em centesimos de porcento:
** 0 = ordenada, 10000 = 100.00% (ordem inversa).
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
