/* ************************************************************************** */
/*                                                                            */
/*                                                     :::      ::::::::      */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+         */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+               */
/*   Created: 2026/12/08 18:00:00 by csimoes          #+#    #+#              */
/*   Updated: 2026/12/08 18:00:00 by csimoes         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	link_back(t_node **head, t_node *node)
{
	if (!*head)
	{
		node->next = node;
		node->prev = node;
		*head = node;
		return ;
	}
	node->next = *head;
	node->prev = (*head)->prev;
	(*head)->prev->next = node;
	(*head)->prev = node;
}

int	stack_add(t_ps *ps, int value)
{
	t_node	*node;
	int		i;

	node = ps->a;
	i = 0;
	while (i++ < ps->size_a)
	{
		if (node->value == value)
			return (0);
		node = node->next;
	}
	node = malloc(sizeof(t_node));
	if (!node)
		return (0);
	node->value = value;
	node->index = 0;
	link_back(&ps->a, node);
	ps->size_a++;
	return (1);
}

void	stack_free(t_node **head)
{
	t_node	*next;

	if (!*head)
		return ;
	(*head)->prev->next = NULL;
	while (*head)
	{
		next = (*head)->next;
		free(*head);
		*head = next;
	}
}

void	assign_index(t_node *a, int size)
{
	t_node	*cmp;
	int		i;
	int		j;

	i = 0;
	while (i++ < size)
	{
		a->index = 0;
		cmp = a->next;
		j = 1;
		while (j++ < size)
		{
			if (cmp->value < a->value)
				a->index++;
			cmp = cmp->next;
		}
		a = a->next;
	}
}

int	is_sorted(t_node *a, int size)
{
	int	i;

	i = 1;
	while (i++ < size)
	{
		if (a->value > a->next->value)
			return (0);
		a = a->next;
	}
	return (1);
}
