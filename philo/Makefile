NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
LDFLAGS =
asan: CFLAGS += -fsanitize=address -g
asan: LDFLAGS += -fsanitize=address
tsan: CFLAGS += -fsanitize=thread -g
tsan: LDFLAGS += -fsanitize=thread

GREEN		= \033[0;32m
RED			= \033[0;31m
RESET		= \033[0m

HEADERS = philo.h

SRCS = 	free_all.c \
		initialize.c \
		launch_thanatos.c \
		launch_philosophers.c \
		main.c \
		parse.c \
		philosophers.c \
		utils.c

OBJS =	$(SRCS:.c=.o)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)
asan: $(NAME)
tsan: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $(NAME)
	@echo -e "$(GREEN)\nphilo compiled successfully\n$(RESET)"

clean:
	rm -f $(OBJS)
	@echo -e "$(RED)\nobject files cleaned\n$(RESET)"

fclean: clean
	rm -f $(NAME)
	@echo -e "$(RED)\nexecutables cleaned\n$(RESET)"

re: fclean all

.PHONY: all clean fclean re asan tsan