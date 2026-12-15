/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: direzend <direzend@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 18:00:00 by csimoes           #+#    #+#             */
/*   Updated: 2026/12/15 16:36:31 by direzend         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Inserts node at the bottom of the circular list.
// If the list is empty, node becomes the head.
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

// Creates a node with value and adds it to the bottom of a.
// Returns 0 if malloc fails and increase size of a.
int	stack_add(t_ps *ps, int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (0);
	node->value = value;
	node->index = 0;
	link_back(&ps->a, node);
	ps->size_a++;
	return (1);
}

// Clear and free list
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

// Calculate and assign to each node its index from 0 to size - 1.
// index its the position the number should be for the list to be
// in the correct order.
void	assign_index(t_node *a, int size)
{
	t_node	*cmp;
	int		i;
	int		j;

	i = 0;
	while (i < size)
	{
		a->index = 0;
		cmp = a->next;
		j = 1;
		while (j < size)
		{
			if (cmp->value < a->value)
				a->index++;
			cmp = cmp->next;
			j++;
		}
		a = a->next;
		i++;
	}
}
