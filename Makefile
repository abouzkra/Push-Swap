# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: abouzkra <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/20 12:07:52 by abouzkra          #+#    #+#              #
#    Updated: 2025/12/09 20:09:40 by abouzkra         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap
LIBFT = libft/libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
MSRCS = parsing.c			  \
		sort.c				  \
		sort_utils.c		  \
		cost.c				  \
		median.c			  \
		free_split.c		  \
		ft_addnode_front.c	  \
		ft_clearlst.c		  \
		ft_newnode.c		  \
		ft_perror.c			  \
		init_stack.c		  \
		push.c				  \
		rotate.c			  \
		rev_rotate.c		  \
		swap.c				  \
		free_stacks.c		  \
		main.c

BSRCS = parsing.c			  \
		sort.c				  \
		sort_utils.c		  \
		cost.c				  \
		median.c			  \
		free_split.c		  \
		ft_addnode_front.c	  \
		ft_clearlst.c		  \
		ft_newnode.c		  \
		ft_perror.c			  \
		init_stack.c		  \
		push.c				  \
		rotate.c			  \
		rev_rotate.c		  \
		swap.c				  \
		free_stacks.c		  \
		get_next_line_bonus.c \
		checker_bonus.c

MOBJS = $(MSRCS:.c=.o)
BOBJS = $(BSRCS:.c=.o)
RM = rm -f

all: $(NAME)

$(LIBFT):
	@make -C libft

$(NAME): $(MOBJS) $(LIBFT)
	$(CC) $(CFLAGS) $^ -o $(NAME)

checker: $(BOBJS) $(LIBFT) 
	$(CC) $(CFLAGS) $^ -o checker

bonus: checker 

%.o: %.c libpush_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(MOBJS) $(BOBJS)
	@make -C libft clean

fclean: clean
	$(RM) $(NAME) checker
	@make -C libft fclean

re: fclean all

.PHONY: all clean fclean re
