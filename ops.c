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

/*
** Swaps the values (and indexes) of the first two nodes.
** Returns 0 if the stack has fewer than 2 elements.
*/
static int	swap(t_node *top)
{
	int	tmp;

	if (!top || top->next == top)
		return (0);
	tmp = top->value;
	top->value = top->next->value;
	top->next->value = tmp;
	tmp = top->index;
	top->index = top->next->index;
	top->next->index = tmp;
	return (1);
}

/*
** Moves the head one step: up = 1 is ra/rb (top goes to bottom),
** up = 0 is rra/rrb (bottom goes to top). Needs 2+ elements.
*/
static int	rotate(t_node **head, int up)
{
	if (!*head || (*head)->next == *head)
		return (0);
	if (up)
		*head = (*head)->next;
	else
		*head = (*head)->prev;
	return (1);
}

/*
** Takes the top node of src and puts it on top of dst,
** updating both sizes. Returns 0 if src is empty.
*/
static int	push(t_node **dst, t_node **src, int *dst_size, int *src_size)
{
	t_node	*node;

	if (!*src)
		return (0);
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
	return (1);
}

/*
** Runs one operation on the stacks. If it changed something,
** counts it and prints its name followed by a newline.
*/
void	do_op(t_ps *ps, t_op op)
{
	int	done;

	done = 0;
	if (op == SA || op == SS)
		done |= swap(ps->a);
	if (op == SB || op == SS)
		done |= swap(ps->b);
	if (op == PA)
		done |= push(&ps->a, &ps->b, &ps->size_a, &ps->size_b);
	if (op == PB)
		done |= push(&ps->b, &ps->a, &ps->size_b, &ps->size_a);
	if (op == RA || op == RR)
		done |= rotate(&ps->a, 1);
	if (op == RB || op == RR)
		done |= rotate(&ps->b, 1);
	if (op == RRA || op == RRR)
		done |= rotate(&ps->a, 0);
	if (op == RRB || op == RRR)
		done |= rotate(&ps->b, 0);
	if (!done)
		return ;
	ps->ops[op]++;
	write(1, &OP_NAMES[op * 4], 3 + (op >= RRA));
}
