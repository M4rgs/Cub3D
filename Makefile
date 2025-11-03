NAME    = cub3D

GCC     = cc
CFLAGS  = -Wall -Wextra -Werror -lm -fsanitize=address -g3

AR      = ar -rc

LIBFT   = libft/libft.a
GNL     = get_next_line/libgnl.a
MLX_A   = mlx/libmlx.a

Headers = cub3d.h get_next_line.h libft/libft.h

SRCS    = cub3d.c \
			src/parsing/check_textures.c\
			 src/parsing/check_colors.c \
			 src/parsing/check_map.c \
			 src/utils/parsing_utils1.c \
			 src/utils/parsing_utils2.c \
			 src/utils/raycasting_utils1.c \
			 src/raycasting/raycasting_calcul.c \
			  src/raycasting/game.c \
			 src/raycasting/raycasting.c


OBJS    = $(SRCS:.c=.o)

MLX_FLAGS = -lXext -lX11

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(GNL) $(MLX_A)
	$(GCC) $(CFLAGS) $(OBJS) $(LIBFT) $(GNL) $(MLX_A) $(MLX_FLAGS) -o $(NAME)

%.o: %.c ${Headers}
	$(GCC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C libft

$(GNL):
	$(MAKE) -C get_next_line

$(MLX_A):
	$(MAKE) -C mlx

clean:
	rm -f $(OBJS)
	$(MAKE) -C libft clean
	$(MAKE) -C get_next_line clean
	$(MAKE) -C mlx clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C libft fclean
	$(MAKE) -C get_next_line fclean

re: fclean all
