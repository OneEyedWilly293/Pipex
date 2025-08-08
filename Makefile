# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/07 19:57:01 by jgueon            #+#    #+#              #
#    Updated: 2025/08/08 10:56:10 by jgueon           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	:= pipex

SRCDIR	:= srcs
INCDIR	:= includes
LIBDIR	:= libft

SRCS	:= $(SRCDIR)/pipex.c \
		   $(SRCDIR)/utils.c \
		   $(SRCDIR)/utils_2.c

OBJS	:= $(SRCS:.c=.o)

CC		:= cc
CFLAGS	:= -Wall -Wextra -Werror -g
IFLAGS	:= -I$(INCDIR) -I$(LIBDIR)
LFLAGS	:= -L$(LIBDIR) -lft

# ---------- rules ----------------------------------------------------------- #

all: $(NAME)

$(NAME): $(OBJS)
	@echo "\033[33m----Compiling library----\033[0m"
	@$(MAKE) -C $(LIBDIR)
	$(CC) $(OBJS) $(LFLAGS) -o $(NAME)
	@echo "\033[32mPipex compiled! ᕦ(\033[31m♥\033[32m_\033[31m♥\033[32m)ᕤ\033[0m"

%.o: %.c
	$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

clean:
	@$(MAKE) -C $(LIBDIR) clean
	rm -f $(OBJS)

fclean: clean
	@$(MAKE) -C $(LIBDIR) fclean
	rm -f $(NAME)
	@echo "\n\033[31mDeleting EVERYTHING! ⌐(ಠ۾ಠ)¬\033[0m\n"

re: fclean all

.PHONY: all clean fclean re