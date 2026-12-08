/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   ops.c                                              :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/08 18:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/08 18:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap(t_node *top)
{
	int	tmp;

	if (!top || top->next == top)
		return ;
	tmp = top->value;
	top->value = top->next->value;
	top->next->value = tmp;
	tmp = top->index;
	top->index = top->next->index;
	top->next->index = tmp;
}

static void	rotate(t_node **head, int up)
{
	if (!*head)
		return ;
	if (up)
		*head = (*head)->next;
	else
		*head = (*head)->prev;
}

static void	push(t_node **dst, t_node **src, int *dst_size, int *src_size)
{
	t_node	*node;

	if (!*src)
		return ;
	node = *src;
	if (node->next == node)
		*src = NULL;
	else
	{
		node->prev->next = node->next;
		node->next->prev = node->prev;
		*src = node->next;
	}
	link_back(dst, node);
	*dst = node;
	(*dst_size)++;
	(*src_size)--;
}

void	do_op(t_ps *ps, t_op op)
{
	if (op == SA || op == SS)
		swap(ps->a);
	if (op == SB || op == SS)
		swap(ps->b);
	if (op == PA)
		push(&ps->a, &ps->b, &ps->size_a, &ps->size_b);
	if (op == PB)
		push(&ps->b, &ps->a, &ps->size_b, &ps->size_a);
	if (op == RA || op == RR)
		rotate(&ps->a, 1);
	if (op == RB || op == RR)
		rotate(&ps->b, 1);
	if (op == RRA || op == RRR)
		rotate(&ps->a, 0);
	if (op == RRB || op == RRR)
		rotate(&ps->b, 0);
	ps->ops[op]++;
	write(1, &OP_NAMES[op * 4], 3 + (op >= RRA));
}
