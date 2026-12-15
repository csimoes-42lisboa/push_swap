/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: direzend <direzend@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 18:00:00 by csimoes           #+#    #+#             */
/*   Updated: 2026/12/15 14:44:14 by direzend         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Returns 1 if any value appears twice in the stack.
int	has_duplicates(t_node *a, int size)
{
	t_node	*cmp;
	int		i;
	int		j;

	i = 0;
	while (i < size)
	{
		i++;
		cmp = a->next;
		j = i;
		while (j < size)
		{
			j++;
			if (cmp->value == a->value)
				return (1);
			cmp = cmp->next;
		}
		a = a->next;
	}
	return (0);
}
