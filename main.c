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
** Adaptativo: escolhe pela desordem (em centesimos de %).
** < 20% -> simples, < 50% -> medio, senao -> complexo.
** Ate 5 numeros o simples sempre gasta menos operacoes.
*/
static t_strategy	choose_strategy(int disorder, int size)
{
	if (size <= 5 || disorder < 2000)
		return (SIMPLE);
	if (disorder < 5000)
		return (MEDIUM);
	return (COMPLEX);
}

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
