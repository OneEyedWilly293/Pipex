NAME	:= pipex
SRCS	:= srcs/pipex.c srcs/utils.c
OBJ		:= ${SRCS:.c=.o}
HEADER	:= -Iincludes

CC		:= cc
CFLAGS	:= -Wall -Wextra -Werror -g

.c.o:	%.o : %.c
			@cc ${CFLAGS} ${HEADER} -c $< -o $(<:.c=.o)

all:	${NAME}

${NAME}: ${OBJS}
			@echo "\033[33m----Compiling library----"
			@make re -C ./libft
			@$(CC) ${OBJS} -Llibft -lft -o ${NAME}
			@echo "\033[32mPipex Compiled! ᕦ(\033[31m♥\033[32m_\033[31m♥\033[32m)ᕤ\n"


clean:
		@make clean -C ./libft
		@rm -f ${OBJS}

fclean:	clean
		@make fclean -C ./libft
		@rm -f ${NAME}
		@echo "\n\033[31mDeleting EVERYTHING! ⌐(ಠ۾ಠ)¬\n"

re:			fclean all

re_bonus:	fclean bonus

party:
					@printf "\033c"
					@echo "\n\033[35m♪┏(・o･)┛♪"
					@sleep 1
					@printf "\033c"
					@echo "\033[1;33m♪┗(・o･)┓♪"
					@sleep 1
					@printf "\033c"
					@echo "\n\033[36m♪┏(・o･)┛♪"
					@sleep 1
					@printf "\033c"
					@echo "\033[34m♪┗(・o･)┓♪\n"

.PHONY: all clean fclean re re_bonus bonus party
