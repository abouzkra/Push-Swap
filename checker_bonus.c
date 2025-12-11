/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouzkra <adnanbouzkraouoi037@gmail.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 16:06:51 by abouzkra          #+#    #+#             */
/*   Updated: 2025/12/09 19:49:51 by abouzkra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpush_swap.h"

int	compress_op(char *str)
{
	if (ft_strlen(str) == 3)
		return (0 | (str[0] << 16 | str[1] << 8 | str[2]));
	else if (ft_strlen(str) == 4)
		return (0 | (str[0] << 24 | str[1] << 16 | str[2] << 8 | str[3]));
	return (-1);
}

static void	execute_op(t_stack **a, t_stack **b, int op)
{
	if (op == OP_SA)
		sa(a, 0);
	else if (op == OP_SB)
		sb(b, 0);
	else if (op == OP_SS)
		ss(a, b, 0);
	else if (op == OP_PA)
		pa(a, b, 0);
	else if (op == OP_PB)
		pb(a, b, 0);
	else if (op == OP_RA)
		ra(a, 0);
	else if (op == OP_RB)
		rb(b, 0);
	else if (op == OP_RR)
		rr(a, b, 0);
	else if (op == OP_RRA)
		rra(a, 0);
	else if (op == OP_RRB)
		rrb(b, 0);
	else if (op == OP_RRR)
		rrr(a, b, 0);
}

static int	checker(t_stack **a, t_stack **b)
{
	char	*line;
	int		op;

	line = get_next_line(0);
	while (line)
	{
		op = compress_op(line);
		if (op != -1)
			execute_op(a, b, op);
		else
			return (free(line), 0);
		free(line);
		line = get_next_line(0);
	}
	if (is_sorted(*a) && (*b)->size == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	return (1);
}

int	main(int ac, char *av[])
{
	t_stack	*a;
	t_stack	*b;

	if (ac == 1)
		return (-1);
	a = parse_arguments(ac, av);
	if (!a)
	{
		ft_perror();
		return (-1);
	}
	b = init_stack();
	if (!checker(&a, &b))
	{
		free_stacks(a, b);
		ft_perror();
		return (-1);
	}
	free_stacks(a, b);
	return (0);
}
