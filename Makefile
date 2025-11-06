NAME    = cub3D
NAME_BONUS = cub3D_bonus

GCC     = cc

CFLAGS  =  -O3 -Wall -Wextra -Werror #-fsanitize=address -g3

LIBFT   = libft/libft.a
GNL     = get_next_line/libgnl.a
MLX_A   = mlx/libmlx.a

Headers       = mandatory/cub3d.h get_next_line/get_next_line.h libft/libft.h
Headers_BONUS = bonus/cub3d_bonus.h get_next_line/get_next_line.h libft/libft.h

SRCS    = mandatory/cub3d.c \
			 mandatory/src/parsing/check_textures.c\
			 mandatory/src/parsing/check_colors.c \
			 mandatory/src/parsing/check_map.c \
			 mandatory/src/parsing/put_textures.c \
			 mandatory/src/parsing/clean_game.c \
			 mandatory/src/utils/parsing_utils1.c \
			 mandatory/src/utils/parsing_utils2.c \
			 mandatory/src/utils/raycasting_utils1.c \
			 mandatory/src/raycasting/raycasting_calcul.c \
			 mandatory/src/raycasting/game.c \
			 mandatory/src/raycasting/movements.c \
			 mandatory/src/raycasting/raycasting.c


SRCS_BONUS = bonus/cub3d_bonus.c \
			 	bonus/src/parsing/check_textures.c\
			 	bonus/src/parsing/check_colors.c \
			 	bonus/src/parsing/check_map.c \
			 	bonus/src/parsing/put_textures.c \
			 	bonus/src/parsing/clean_game.c \
			 	bonus/src/utils/parsing_utils1.c \
			 	bonus/src/utils/parsing_utils2.c \
			 	bonus/src/utils/raycasting_utils1.c \
			 	bonus/src/raycasting/raycasting_calcul.c \
			 	bonus/src/raycasting/game.c \
			 	bonus/src/raycasting/movements.c \
			 	bonus/src/raycasting/raycasting.c \
			 	bonus/src/parsing/open_doors.c \
				bonus/src/parsing/mouse_move.c


OBJS    = $(SRCS:.c=.o)

OBJS_BONUS    = $(SRCS_BONUS:.c=.o)

MLX_FLAGS = -lXext -lX11

all: $(NAME)


$(NAME): $(OBJS) $(LIBFT) $(GNL) $(MLX_A)
	$(GCC) $(CFLAGS) $(OBJS) $(LIBFT) $(GNL) $(MLX_A) $(MLX_FLAGS) -lm -o $(NAME)


bonus: $(NAME_BONUS)


$(NAME_BONUS):  $(OBJS_BONUS) $(LIBFT) $(GNL) $(MLX_A)
	$(GCC) $(CFLAGS) $(OBJS_BONUS) $(LIBFT) $(GNL) $(MLX_A) $(MLX_FLAGS) -lm -o $(NAME_BONUS)

%.o: %.c ${Headers} ${Headers_BONUS}
	$(GCC) $(CFLAGS) -c $< -o $@


$(LIBFT):
	make  -C libft


$(GNL):
	make -C get_next_line


$(MLX_A):
	make -C mlx

clean:
	rm -f $(OBJS)
	rm -f $(OBJS_BONUS)
	make -C libft clean
	make -C get_next_line clean
	make -C mlx clean

fclean: clean
	rm -f $(NAME)
	rm -f $(NAME_BONUS)
	make -C libft fclean
	make -C get_next_line fclean

re: fclean all








###### checki map w7da machi joj 