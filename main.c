/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/08 18:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/10 12:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Sets every field of the program state to its starting value:
** empty stacks, adaptive strategy, no bench, all counters at 0.
*/
static void	ps_init(t_ps *ps)
{
	int	i;

	ps->a = NULL;
	ps->b = NULL;
	ps->size_a = 0;
	ps->size_b = 0;
	ps->strategy = ADAPTIVE;
	ps->adaptive = 0;
	ps->disorder = 0;
	ps->bench = 0;
	i = 0;
	while (i < OP_COUNT)
		ps->ops[i++] = 0;
}

/*
** Adaptive choice by disorder (hundredths of a percent):
** < 20% -> simple, < 50% -> medium, otherwise -> complex.
** Up to 5 numbers simple always uses fewer operations.
*/
static t_strategy	choose_strategy(int disorder, int size)
{
	if (size <= 5 || disorder < 2000)
		return (SIMPLE);
	if (disorder < 5000)
		return (MEDIUM);
	return (COMPLEX);
}

/*
** Resolves the adaptive choice, then runs the chosen sort.
** Does nothing if stack a is already sorted.
*/
static void	run_strategy(t_ps *ps)
{
	if (ps->strategy == ADAPTIVE)
	{
		ps->adaptive = 1;
		ps->strategy = choose_strategy(ps->disorder, ps->size_a);
	}
	if (is_sorted(ps->a, ps->size_a))
		return ;
	if (ps->strategy == SIMPLE)
		sort_simple(ps);
	else if (ps->strategy == MEDIUM)
		sort_medium(ps);
	else
		sort_complex(ps);
}

/*
** Parses the arguments (prints Error on failure), gives each number
** its index, measures the disorder, sorts and prints the bench.
*/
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
		ps.disorder = compute_disorder(ps.a, ps.size_a);
		run_strategy(&ps);
		if (ps.bench)
			print_bench(&ps);
	}
	stack_free(&ps.a);
	stack_free(&ps.b);
	return (0);
}
