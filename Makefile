# ****************************************************************************
#                                                                             #
#                                                    :::      ::::::::        #
#  Makefile                                           :+:      :+:    :+:     #
#                                               +:+ +:+         +:+           #
#  By: csimoes <csimoes@student.42lisboa.com>     +#+  +:+       +#+          #
#                                           +#+#+#+#+#+   +#+                 #
#  Created: 2026/12/08 18:00:00 by csimoes          #+#    #+#                #
#  Updated: 2026/12/10 12:00:00 by csimoes         ###   ########.fr          #
#                                                                             #
# ****************************************************************************

NAME	= push_swap
CC		= cc
CFLAGS	= -Wall -Wextra -Werror
SRCS	= main.c parse.c stack.c ops.c validate.c disorder.c bench.c \
		  sort_utils.c sort_simple.c sort_medium.c sort_complex.c
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
