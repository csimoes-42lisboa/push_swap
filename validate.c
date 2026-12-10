/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/08 18:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/08 18:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Returns 1 if any value appears twice in the stack.
*/
int	has_duplicates(t_node *a, int size)
{
	t_node	*cmp;
	int		i;
	int		j;

	i = 0;
	while (i++ < size)
	{
		cmp = a->next;
		j = i;
		while (j++ < size)
		{
			if (cmp->value == a->value)
				return (1);
			cmp = cmp->next;
		}
		a = a->next;
	}
	return (0);
}
