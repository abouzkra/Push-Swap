/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libpush_swap.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouzkra <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 08:11:30 by abouzkra          #+#    #+#             */
/*   Updated: 2025/12/09 18:38:23 by abouzkra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBPUSH_SWAP_H
# define LIBPUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include "libft/libft.h"

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 32
# endif

typedef struct s_node
{
	int				data;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		size;
}	t_stack;

typedef struct s_cost
{
	int		total;
	int		a_moves;
	int		b_moves;
	int		a_dir;
	int		b_dir;
	t_node	*target;
}	t_cost;

typedef enum e_op
{
	OP_SA = 's' << 16 | 'a' << 8 | '\n',
	OP_SB = 's' << 16 | 'b' << 8 | '\n',
	OP_SS = 's' << 16 | 'b' << 8 | '\n',
	OP_PA = 'p' << 16 | 'a' << 8 | '\n',
	OP_PB = 'p' << 16 | 'b' << 8 | '\n',
	OP_RA = 'r' << 16 | 'a' << 8 | '\n',
	OP_RB = 'r' << 16 | 'b' << 8 | '\n',
	OP_RR = 'r' << 16 | 'r' << 8 | '\n',
	OP_RRA = 'r' << 24 | 'r' << 16| 'a' << 8 | '\n',
	OP_RRB = 'r' << 24 | 'r' << 16| 'b' << 8 | '\n',
	OP_RRR = 'r' << 24 | 'r' << 16| 'r' << 8 | '\n',
}	t_op;

void	ft_perror(void);
void	free_split(char **split);
t_node	*ft_newnode(int data);
void	ft_clearlst(t_node *head);
t_node	*ft_addnode_front(t_node **head, int data);
t_stack	*parse_arguments(int ac, char **av);
void	free_stacks(t_stack *a, t_stack *b);
char	*get_next_line(int fd);
int		op_to_int(char *op);

int		is_sorted(t_stack *a);
t_node	*find_max_node(t_node *head);
t_node	*find_min_node(t_node *head);
t_cost	cost_to_insert(t_stack **a, t_stack **b, t_node *b_node);
int		find_median(t_stack *s);
void	sort3(t_stack **a);
void	sort(t_stack **a, t_stack **b);

t_stack	*init_stack(void);
void	sa(t_stack **a, int print);
void	sb(t_stack **b, int print);
void	ss(t_stack **a, t_stack **b, int print);
void	pa(t_stack **a, t_stack **b, int print);
void	pb(t_stack **a, t_stack **b, int print);
void	ra(t_stack **a, int print);
void	rb(t_stack **b, int print);
void	rr(t_stack **a, t_stack **b, int print);
void	rra(t_stack **a, int print);
void	rrb(t_stack **b, int print);
void	rrr(t_stack **a, t_stack **b, int print);

#endif
