# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: wini <wini@student.42.fr>                  +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/07 19:14:29 by wini              #+#    #+#              #
#    Updated: 2026/01/12 01:27:28 by wini             ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME_CLIENT        = client
NAME_SERVER        = server
NAME_CLIENT_BONUS  = client_bonus
NAME_SERVER_BONUS  = server_bonus

CC      = cc
CFLAGS  = -Wall -Wextra -Werror -g

SRC_DIR        = src
LIBFT_DIR      = libs/libft
FT_PRINTF_DIR  = libs/ft_printf

INCLUDES = -Iincludes -I$(LIBFT_DIR) -I$(FT_PRINTF_DIR)

SRC_CLIENT        = $(SRC_DIR)/client.c
SRC_SERVER        = $(SRC_DIR)/server.c
SRC_CLIENT_BONUS  = $(SRC_DIR)/client_bonus.c
SRC_SERVER_BONUS  = $(SRC_DIR)/server_bonus.c

OBJ_CLIENT        = $(SRC_CLIENT:.c=.o)
OBJ_SERVER        = $(SRC_SERVER:.c=.o)
OBJ_CLIENT_BONUS  = $(SRC_CLIENT_BONUS:.c=.o)
OBJ_SERVER_BONUS  = $(SRC_SERVER_BONUS:.c=.o)

LIBFT_A     = $(LIBFT_DIR)/libft.a
FT_PRINTF_A = $(FT_PRINTF_DIR)/libftprintf.a

all: libft ft_printf $(NAME_CLIENT) $(NAME_SERVER)

bonus: libft ft_printf $(NAME_CLIENT_BONUS) $(NAME_SERVER_BONUS)

$(NAME_CLIENT): $(OBJ_CLIENT) $(LIBFT_A) $(FT_PRINTF_A)
	$(CC) $(CFLAGS) $(OBJ_CLIENT) $(LIBFT_A) $(FT_PRINTF_A) -o $(NAME_CLIENT)

$(NAME_SERVER): $(OBJ_SERVER) $(LIBFT_A) $(FT_PRINTF_A)
	$(CC) $(CFLAGS) $(OBJ_SERVER) $(LIBFT_A) $(FT_PRINTF_A) -o $(NAME_SERVER)

$(NAME_CLIENT_BONUS): $(OBJ_CLIENT_BONUS) $(LIBFT_A) $(FT_PRINTF_A)
	$(CC) $(CFLAGS) $(OBJ_CLIENT_BONUS) $(LIBFT_A) $(FT_PRINTF_A) -o $(NAME_CLIENT_BONUS)

$(NAME_SERVER_BONUS): $(OBJ_SERVER_BONUS) $(LIBFT_A) $(FT_PRINTF_A)
	$(CC) $(CFLAGS) $(OBJ_SERVER_BONUS) $(LIBFT_A) $(FT_PRINTF_A) -o $(NAME_SERVER_BONUS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

libft:
	@$(MAKE) -C $(LIBFT_DIR)

ft_printf:
	@$(MAKE) -C $(FT_PRINTF_DIR)

clean:
	rm -f $(OBJ_CLIENT) $(OBJ_SERVER) $(OBJ_CLIENT_BONUS) $(OBJ_SERVER_BONUS)
	@$(MAKE) clean -C $(LIBFT_DIR)
	@$(MAKE) clean -C $(FT_PRINTF_DIR)

fclean: clean
	rm -f $(NAME_CLIENT) $(NAME_SERVER) $(NAME_CLIENT_BONUS) $(NAME_SERVER_BONUS)
	@$(MAKE) fclean -C $(LIBFT_DIR)
	@$(MAKE) fclean -C $(FT_PRINTF_DIR)

re: fclean all

.PHONY: all bonus clean fclean re libft ft_printf
