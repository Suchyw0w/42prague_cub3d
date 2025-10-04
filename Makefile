CC			= cc 
CFLAGS		= -Wall -Wextra -Werror
NAME		= cub3D
SRCD = ./src/
SRC = close.c libft_utils.c map_parse.c utils.c textures_utils.c ft_split.c \
main.c draw_floor_ceiling.c memory.c map_init.c textures.c raycast.c \
movement.c libft_utils_2.c raycast_utils.c rotation.c

SRCF = $(addprefix $(SRCD),$(SRC))
OBJD = ./objs/
HEADD = ./incl/
HEADF = raycast.h
INCL = -lm -Lmlx_linux -lmlx -lX11 -lXext
MLX = mlx_linux
RM			= rm -f
OBJF		= $(SRCF:$(SRCD)%.c=$(OBJD)%.o)
BUILD		= $(OBJF:$(OBJD)%.o)

all:		mlx ${NAME}

$(NAME):	${OBJF}
			$(CC) $(CFLAGS) $(SRCF) ${INCL} -o $(NAME) -L $(HEADD)

$(OBJD)%.o: $(SRCD)%.c
			@mkdir -p $(OBJD)
			$(CC) $(CFLAGS) -I ${HEADD} -c -o $@ $<

mlx:		
			$(MAKE) -C $(MLX)

clean:
			${RM} ${OBJF}

fclean:		clean
			${RM} ${NAME}
			$(MAKE) -C $(MLX) clean

re:			fclean all

.PHONY:		all clean fclean re