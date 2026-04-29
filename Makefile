##
## EPITECH PROJECT, 2026
## G-PSU-200-MAR-2-1-minishell1-16
## File description:
## Makefile
##

SRC = mysh.c lib/my/*.c src/*.c
OBJ = $(SRC:.c=.o)
NAME = libmy.a 

all    :    $(NAME)

$(NAME):
	clang -c $(SRC)
	ar rc libmy.a *.o
	clang -o mysh mysh.c -I./include/ -L./ -lmy

clean: 
	rm -f *.o
	rm -f *~
	rm -f *Zone.Identifier
	rm -f *.pch

fclean: clean
	rm -f mysh libmy.a

re: fclean all 

valgrind:
	$(CC) $(SRC) -o $(NAME) -I../include/my.h -g3
