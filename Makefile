NAME = libasm.a

NASM = nasm
CC = gcc
AR = ar

CFLAGS = -Wall -Wextra -Werror
NASMFLAGS = -f elf64

SRCS = src/ft_strlen.s \
       src/ft_strcpy.s \
       src/ft_strcmp.s \
       src/ft_write.s \
       src/ft_read.s \
       src/ft_strdup.s \
       src/ft_calloc.s

OBJS = $(SRCS:.s=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) rcs $(NAME) $(OBJS)

src/%.o: src/%.s
	$(NASM) $(NASMFLAGS) $< -o $@

test: $(NAME) main.c
	$(CC) $(CFLAGS) -Iinclude main.c $(NAME) -o test

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) test

re: fclean all

.PHONY: all clean fclean re test