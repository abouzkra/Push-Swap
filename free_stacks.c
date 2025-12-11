/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_stacks.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouzkra <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 17:04:39 by abouzkra          #+#    #+#             */
/*   Updated: 2025/12/08 17:05:39 by abouzkra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpush_swap.h"

void	free_stacks(t_stack *a, t_stack *b)
{
	if (a)
	{
		ft_clearlst(a->top);
		free(a);
	}
	if (b)
	{
		ft_clearlst(b->top);
		free(b);
	}
}
