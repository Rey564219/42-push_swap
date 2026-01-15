# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yukmiyah <yukmiyah@student.42tokyo.jp>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/08 17:23:38 by yukmiyah          #+#    #+#              #
#    Updated: 2025/12/08 17:23:38 by yukmiyah         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME        = push_swap

CC          = cc
CFLAGS      = -Wall -Wextra -Werror

SRCDIR      = src
OBJDIR      = obj

SRCS = \
	$(SRCDIR)/main.c \
	$(SRCDIR)/parse_args.c \
	$(SRCDIR)/utils_small_sort.c \
	$(SRCDIR)/utils.c \
	$(SRCDIR)/utils2.c \
	$(SRCDIR)/utils_ops.c \
	$(SRCDIR)/compress.c \
	$(SRCDIR)/small_sort.c \
	$(SRCDIR)/radix_sort.c \
	$(SRCDIR)/stack_ops1.c \
	$(SRCDIR)/stack_ops2.c \
	$(SRCDIR)/stack_ops3.c \
	$(SRCDIR)/stack_ops4.c \
	$(SRCDIR)/push_back.c \
	$(SRCDIR)/is_sorted.c \
	$(SRCDIR)/ft_split.c \

OBJS = $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) -Iincludes

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@ -Iincludes

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re