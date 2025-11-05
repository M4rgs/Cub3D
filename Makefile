NAME    = cub3D

GCC     = cc

CFLAGS  =  -O3

LIBFT   = libft/libft.a
GNL     = get_next_line/libgnl.a
MLX_A   = mlx/libmlx.a

Headers = cub3d.h get_next_line/get_next_line.h libft/libft.h

SRCS    = cub3d.c \
			 src/parsing/check_textures.c\
			 src/parsing/check_colors.c \
			 src/parsing/check_map.c \
			 src/parsing/put_textures.c \
			 src/parsing/clean_game.c \
			 src/utils/parsing_utils1.c \
			 src/utils/parsing_utils2.c \
			 src/utils/raycasting_utils1.c \
			 src/raycasting/raycasting_calcul.c \
			 src/raycasting/game.c \
			 src/raycasting/movements.c \
			 src/raycasting/raycasting.c


OBJS    = $(SRCS:.c=.o)

MLX_FLAGS = -lXext -lX11

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(GNL) $(MLX_A)
	$(GCC) $(CFLAGS) $(OBJS) $(LIBFT) $(GNL) $(MLX_A) $(MLX_FLAGS) -lm -o $(NAME)

%.o: %.c ${Headers}
	$(GCC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	make  -C libft

$(GNL):
	make -C get_next_line

$(MLX_A):
	make -C mlx

clean:
	rm -f $(OBJS)
	make -C libft clean
	make -C get_next_line clean
	make -C mlx clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean
	make -C get_next_line fclean

re: fclean all








###### checki map w7da machi joj 