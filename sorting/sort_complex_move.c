/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex_move.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeanbarr <jeanbarr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:30:00 by fercarva          #+#    #+#             */
/*   Updated: 2026/11/30 13:58:23 by jeanbarr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

t_node	*part_head(t_stack *a, t_stack *b, t_loc loc)
{
	if (loc == TOP_A)
		return (a->head);
	if (loc == BOTTOM_A)
		return (a->tail);
	if (loc == TOP_B)
		return (b->head);
	return (b->tail);
}

int	part_min(t_stack *a, t_stack *b, t_part *part)
{
	t_node	*node;
	int		min;
	int		i;

	node = part_head(a, b, part->loc);
	min = node->index;
	i = 0;
	while (node && i < part->size)
	{
		if (node->index < min)
			min = node->index;
		if (part->loc == TOP_A || part->loc == TOP_B)
			node = node->next;
		else
			node = node->prev;
		i++;
	}
	return (min);
}

void	move_part(t_stack *a, t_stack *b, t_loc from, t_loc to)
{
	if (from == BOTTOM_A)
		rra(a);
	else if (from == BOTTOM_B)
		rrb(b);
	if ((from == TOP_A || from == BOTTOM_A) && (to == TOP_B || to == BOTTOM_B))
		pb(a, b);
	else if ((from == TOP_B || from == BOTTOM_B)
		&& (to == TOP_A || to == BOTTOM_A))
		pa(a, b);
	if (to == BOTTOM_A)
		ra(a);
	else if (to == BOTTOM_B)
		rb(b);
}

void	fix_part_loc(t_stack *a, t_stack *b, t_part *part)
{
	if (part->loc == BOTTOM_A && a->size == part->size)
		part->loc = TOP_A;
	else if (part->loc == BOTTOM_B && b->size == part->size)
		part->loc = TOP_B;
}
