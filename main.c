/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/08 18:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/08 18:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

static void	ps_init(t_ps *ps)
{
	int	i;

	ps->a = NULL;
	ps->b = NULL;
	ps->size_a = 0;
	ps->size_b = 0;
	ps->strategy = ADAPTIVE;
	ps->bench = 0;
	i = 0;
	while (i < OP_COUNT)
		ps->ops[i++] = 0;
}

static void	debug_print(t_node *head, int size, char name)
{
	int	i;

	printf("=== Stack %c (size: %d) ===\n", name, size);
	i = 0;
	while (i++ < size)
	{
		printf("val=%d | idx=%d\n", head->value, head->index);
		head = head->next;
	}
}

int	main(int argc, char **argv)
{
	t_ps	ps;

	ps_init(&ps);
	if (!parse_args(&ps, argc, argv) || has_duplicates(ps.a, ps.size_a))
	{
		stack_free(&ps.a);
		write(2, "Error\n", 6);
		return (1);
	}
	if (ps.size_a > 0)
	{
		assign_index(ps.a, ps.size_a);
		printf("strategy=%d | bench=%d | is_sorted=%d\n",
			ps.strategy, ps.bench, is_sorted(ps.a, ps.size_a));
		debug_print(ps.a, ps.size_a, 'A');
	}
	stack_free(&ps.a);
	stack_free(&ps.b);
	return (0);
}
