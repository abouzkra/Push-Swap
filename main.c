/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouzkra <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 08:35:56 by abouzkra          #+#    #+#             */
/*   Updated: 2025/12/09 19:50:01 by abouzkra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libpush_swap.h"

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
	if (!is_sorted(a))
		sort(&a, &b);
	free_stacks(a, b);
	return (0);
}
