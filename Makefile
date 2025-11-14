NAME = so_long
BONUS_NAME = so_long_bonus
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
INCLUDES = -I include -I mlx -I src/get_next_line
MLX = mlx/libmlx.a
SRCDIR = src
OBJDIR = obj
SRCS = src/ft_printf/libft/ft_putchar.c \
		src/ft_printf/libft/ft_puthexa.c \
		src/ft_printf/libft/ft_putnbr.c \
		src/ft_printf/libft/ft_putptr.c \
		src/ft_printf/libft/ft_putstr.c \
		src/ft_printf/libft/ft_putunsigned.c \
		src/ft_printf/libft/print_char.c \
		src/ft_printf/ft_printf.c \
		src/ft_printf/handling.c \
		src/ft_printf/handling2.c \
		src/get_next_line/get_next_line_utils.c \
		src/get_next_line/get_next_line.c \
		src/libft/ft_itoa.c \
		src/libft/ft_putstr.c \
		src/libft/ft_strchr.c \
		src/libft/ft_strlen.c \
		src/solong/check.c \
		src/solong/check2.c \
		src/solong/main.c \
		src/solong/map.c \
		src/solong/render.c \
		src/solong/utils.c \
		src/solong/utils2.c 


SRCS_BONUS = src/ft_printf/libft/ft_putchar.c \
		src/ft_printf/libft/ft_puthexa.c \
		src/ft_printf/libft/ft_putnbr.c \
		src/ft_printf/libft/ft_putptr.c \
		src/ft_printf/libft/ft_putstr.c \
		src/ft_printf/libft/ft_putunsigned.c \
		src/ft_printf/libft/print_char.c \
		src/ft_printf/ft_printf.c \
		src/ft_printf/handling.c \
		src/ft_printf/handling2.c \
		src/get_next_line/get_next_line_utils.c \
		src/get_next_line/get_next_line.c \
		src/libft/ft_itoa.c \
		src/libft/ft_putstr.c \
		src/libft/ft_strchr.c \
		src/libft/ft_strlen.c \
		src/solong_bonus/animation.c \
		src/solong_bonus/attack.c \
		src/solong_bonus/check.c \
		src/solong_bonus/check2.c \
		src/solong_bonus/enemy.c \
		src/solong_bonus/enemy2.c \
		src/solong_bonus/main.c \
		src/solong_bonus/map.c \
		src/solong_bonus/render.c \
		src/solong_bonus/time.c \
		src/solong_bonus/utils.c \
		src/solong_bonus/utils2.c

OBJS = obj/ft_printf/libft/ft_putchar.o \
	   obj/ft_printf/libft/ft_puthexa.o \
	   obj/ft_printf/libft/ft_putnbr.o \
	   obj/ft_printf/libft/ft_putptr.o \
	   obj/ft_printf/libft/ft_putstr.o \
	   obj/ft_printf/libft/ft_putunsigned.o \
	   obj/ft_printf/libft/print_char.o \
	   obj/ft_printf/ft_printf.o \
	   obj/ft_printf/handling.o \
	   obj/ft_printf/handling2.o \
	   obj/get_next_line/get_next_line_utils.o \
	   obj/get_next_line/get_next_line.o \
	   obj/libft/ft_itoa.o \
	   obj/libft/ft_putstr.o \
	   obj/libft/ft_strchr.o \
	   obj/libft/ft_strlen.o \
	   obj/solong/check.o \
	   obj/solong/check2.o \
	   obj/solong/main.o \
	   obj/solong/map.o \
	   obj/solong/render.o \
	   obj/solong/utils.o \
	   obj/solong/utils2.o

OBJS_BONUS = obj/ft_printf/libft/ft_putchar.o \
			 obj/ft_printf/libft/ft_puthexa.o \
			 obj/ft_printf/libft/ft_putnbr.o \
			 obj/ft_printf/libft/ft_putptr.o \
			 obj/ft_printf/libft/ft_putstr.o \
			 obj/ft_printf/libft/ft_putunsigned.o \
			 obj/ft_printf/libft/print_char.o \
			 obj/ft_printf/ft_printf.o \
			 obj/ft_printf/handling.o \
			 obj/ft_printf/handling2.o \
			 obj/get_next_line/get_next_line_utils.o \
			 obj/get_next_line/get_next_line.o \
			 obj/libft/ft_itoa.o \
			 obj/libft/ft_putstr.o \
			 obj/libft/ft_strchr.o \
			 obj/libft/ft_strlen.o \
			 obj/solong_bonus/animation.o \
			 obj/solong_bonus/attack.o \
			 obj/solong_bonus/check.o \
			 obj/solong_bonus/check2.o \
			 obj/solong_bonus/enemy.o \
			 obj/solong_bonus/enemy2.o \
			 obj/solong_bonus/main.o \
			 obj/solong_bonus/map.o \
			 obj/solong_bonus/render.o \
			 obj/solong_bonus/time.o \
			 obj/solong_bonus/utils.o \
			 obj/solong_bonus/utils2.o

all: $(NAME)

$(NAME): $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $(OBJS) $(MLX) -lm -lX11 -lXext

bonus: $(MLX) $(OBJS_BONUS)
	$(CC) $(CFLAGS) $(INCLUDES) -o $(BONUS_NAME) $(OBJS_BONUS) $(MLX) -lm -lX11 -lXext

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR) $(OBJDIR)/get_next_line $(OBJDIR)/solong $(OBJDIR)/libft $(OBJDIR)/ft_printf $(OBJDIR)/ft_printf/libft $(OBJDIR)/solong_bonus
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(MLX):
	$(MAKE) -C mlx

clean:
	$(MAKE) -C mlx clean
	rm -f $(OBJS) $(OBJS_BONUS)
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all clean fclean re bonus
