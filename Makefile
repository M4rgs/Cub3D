NAME    = cub3D
NAME_BONUS = cub3D_bonus

GCC     = cc

CFLAGS  =  -O3 -Wall -Wextra -Werror #-fsanitize=address -g3

MLX_A   = mlx/libmlx.a

Headers       = mandatory/cub3d.h mandatory/src/get_next_line/get_next_line.h
Headers_BONUS = bonus/cub3d_bonus.h bonus/src/get_next_line/get_next_line.h

SRCS    = 	mandatory/cub3d.c \
			 mandatory/src/parsing/check_textures.c\
			 mandatory/src/parsing/check_colors.c \
			 mandatory/src/parsing/check_map.c \
			 mandatory/src/parsing/put_textures.c \
			 mandatory/src/parsing/clean_game.c \
			 mandatory/src/utils/parsing_utils1.c \
			 mandatory/src/utils/parsing_utils2.c \
			 mandatory/src/utils/parsing_utils3.c \
			 mandatory/src/utils/helper_functions.c \
			 mandatory/src/utils/helper_functions2.c \
			 mandatory/src/utils/ft_split.c \
			 mandatory/src/utils/raycasting_utils1.c \
			 mandatory/src/raycasting/raycasting_calcul.c \
			 mandatory/src/raycasting/game.c \
			 mandatory/src/raycasting/movements.c \
			 mandatory/src/raycasting/rotations.c \
			 mandatory/src/raycasting/raycasting.c \
			 mandatory/src/get_next_line/get_next_line.c \
			 mandatory/src/get_next_line/get_next_line_utils.c


SRCS_BONUS = 	bonus/cub3d_bonus.c \
			 	bonus/src/parsing/check_textures.c\
			 	bonus/src/parsing/check_colors.c \
			 	bonus/src/parsing/check_map.c \
			 	bonus/src/parsing/put_textures.c \
			 	bonus/src/parsing/clean_game.c \
			 	bonus/src/utils/parsing_utils1.c \
			 	bonus/src/utils/parsing_utils2.c \
			 	bonus/src/utils/parsing_utils3.c \
				bonus/src/utils/helper_functions.c \
			 	bonus/src/utils/helper_functions2.c \
			 	bonus/src/utils/ft_split.c \
			 	bonus/src/utils/raycasting_utils1.c \
			 	bonus/src/raycasting/raycasting_calcul.c \
			 	bonus/src/raycasting/game.c \
			 	bonus/src/raycasting/movements.c \
			 	bonus/src/raycasting/rotations.c \
			 	bonus/src/raycasting/raycasting.c \
			 	bonus/src/bonus/open_doors.c \
				bonus/src/bonus/mouse_move.c \
				bonus/src/bonus/mini_map.c \
				bonus/src/bonus/animation.c \
				bonus/src/get_next_line/get_next_line.c \
				bonus/src/get_next_line/get_next_line_utils.c 


OBJS    = $(SRCS:.c=.o)

OBJS_BONUS    = $(SRCS_BONUS:.c=.o)

MLX_FLAGS = -lXext -lX11

all: $(NAME)


$(NAME): $(OBJS)
	$(GCC) $(CFLAGS) $(OBJS) $(MLX_A) $(MLX_FLAGS) -lm -o $(NAME)


bonus: $(NAME_BONUS)


$(NAME_BONUS): $(OBJS_BONUS)
	$(GCC) $(CFLAGS) $(OBJS_BONUS) $(MLX_A) $(MLX_FLAGS) -lm -o $(NAME_BONUS)


mandatory/%.o: mandatory/%.c ${Headers}
	$(GCC) $(CFLAGS) -c $< -o $@

bonus/%.o: bonus/%.c ${Headers_BONUS}
	$(GCC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	rm -f $(OBJS_BONUS)

fclean: clean
	rm -f $(NAME)
	rm -f $(NAME_BONUS)

re: fclean all
