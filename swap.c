/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouzkra <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 11:46:34 by abouzkra          #+#    #+#             */
/*   Updated: 2025/12/08 10:09:20 by abouzkra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpush_swap.h"

static void	swap(t_stack **s)
{
	t_node	*top;
	t_node	*second;
	t_node	*tail;

	if (!*s || (*s)->size < 2)
		return ;
	top = (*s)->top;
	second = top->next;
	tail = top->prev;
	if ((*s)->size == 2)
	{
		top->next = second;
		second->prev = top;
	}
	else
	{
		second->next->prev = top;
		second->prev = top->prev;
		top->next = second->next;
		tail->next = second;
	}
	top->prev = second;
	second->next = top;
	(*s)->top = second;
}

void	sa(t_stack **a, int print)
{
	if (!a || !*a)
		return ;
	swap(a);
	if (print)
		write(1, "sa\n", 3);
}

void	sb(t_stack **b, int print)
{
	if (!b || !*b)
		return ;
	swap(b);
	if (print)
		write(1, "sb\n", 3);
}

void	ss(t_stack **a, t_stack **b, int print)
{
	if (!a || !b || !*a || !*b)
		return ;
	swap(a);
	swap(b);
	if (print)
		write(1, "ss\n", 3);
}
