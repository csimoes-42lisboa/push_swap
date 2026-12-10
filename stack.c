/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 18:00:00 by csimoes           #+#    #+#             */
/*   Updated: 2026/12/10 12:58:47 by csimoes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Inserts node at the bottom of the circular list (before head).
** If the list is empty, node becomes the head.
*/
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

/*
** Creates a node with value and adds it to the bottom of a.
** Returns 0 if malloc fails.
*/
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

/*
** Breaks the circle and frees every node. Sets *head to NULL.
*/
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

/*
** Gives each node its index: how many values are smaller than it
** (its position in the sorted list, from 0 to size - 1).
*/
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
		while (j++ < size)
		{
			if (cmp->value < a->value)
				a->index++;
			cmp = cmp->next;
		}
		a = a->next;
		i++;
	}
}

/*
** Returns 1 if the values are in ascending order from the top.
*/
int	is_sorted(t_node *a, int size)
{
	int	i;

	i = 1;
	while (i < size)
	{
		if (a->value > a->next->value)
			return (0);
		a = a->next;
		i++;
	}
	return (1);
}
