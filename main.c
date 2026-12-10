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
	ps->mistakes = 0;
	ps->pairs = 0;
	ps->disorder = 0;
	ps->bench = 0;
	i = 0;
	while (i < OP_COUNT)
		ps->ops[i++] = 0;
}

/*
** Adaptive choice by the exact disorder d = mistakes / pairs
** (compared without division, so there is no rounding):
** d < 0.2 -> simple, d < 0.5 -> medium, otherwise -> complex.
*/
static t_strategy	choose_strategy(t_ps *ps)
{
	if (ps->mistakes * 5 < ps->pairs || ps->pairs == 0)
		return (SIMPLE);
	if (ps->mistakes * 2 < ps->pairs)
		return (MEDIUM);
	return (COMPLEX);
}

/*
** Resolves the adaptive choice, then runs the chosen sort.
** Does nothing if stack a is already sorted. Up to 5 numbers every
** strategy uses the small sort (at most 10 operations): for such a
** tiny n all classes are constant and this is the cheapest.
*/
static void	run_strategy(t_ps *ps)
{
	if (ps->strategy == ADAPTIVE)
	{
		ps->adaptive = 1;
		ps->strategy = choose_strategy(ps);
	}
	if (is_sorted(ps->a, ps->size_a))
		return ;
	if (ps->size_a <= 5 || ps->strategy == SIMPLE)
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
		compute_disorder(&ps);
		run_strategy(&ps);
		if (ps.bench)
			print_bench(&ps);
	}
	stack_free(&ps.a);
	stack_free(&ps.b);
	return (0);
}
