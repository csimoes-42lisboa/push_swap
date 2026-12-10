/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/08 18:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/10 12:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

# define OP_NAMES "sa\n sb\n ss\n pa\n pb\n ra\n rb\n rr\n rra\nrrb\nrrr\n"

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_COUNT
}	t_op;

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_ps
{
	t_node		*a;
	t_node		*b;
	int			size_a;
	int			size_b;
	t_strategy	strategy;
	int			adaptive;
	long		mistakes;
	long		pairs;
	long		disorder;
	int			bench;
	int			ops[OP_COUNT];
}	t_ps;

int		parse_args(t_ps *ps, int argc, char **argv);
void	link_back(t_node **head, t_node *node);
int		stack_add(t_ps *ps, int value);
void	stack_free(t_node **head);
void	assign_index(t_node *a, int size);
int		is_sorted(t_node *a, int size);
int		has_duplicates(t_node *a, int size);
void	do_op(t_ps *ps, t_op op);
void	compute_disorder(t_ps *ps);
void	bring_to_top(t_ps *ps, int index, int in_b);
void	sort_small(t_ps *ps);
void	sort_simple(t_ps *ps);
void	sort_medium(t_ps *ps);
void	sort_complex(t_ps *ps);
void	print_bench(t_ps *ps);

#endif
