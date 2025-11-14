##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Create a makefile
##

SRC	=	lib/my/my_put_nbr.c \
		lib/my/my_putchar.c \
		lib/my/my_putstr.c \
		lib/my/my_revstr.c \
		lib/my/my_strlen.c \
		lib/my/my_int_to_str.c \
		lib/my/init_map.c \
		lib/my/fill_square.c \
		lib/my/str_to_int.c

OBJ		= 	$(SRC:.c=.o)

CC 		=	epiclang -g3 -Wextra 

NAME	=	libmy.a

BIN		= 	setting_up

TEST 	=	unit_tests

all:	$(NAME)

$(NAME):	$(OBJ)
		ar rc lib/my/$(NAME) $(OBJ)
		cp lib/my/my.h include/my.h
		$(CC) -o $(BIN) setting_up.c lib/my/libmy.a

clean:
		rm -f $(OBJ)

fclean:		clean
		rm -f lib/my/$(NAME)
		rm -f $(NAME)
		rm -f $(BIN)

re: 		fclean all

unit_tests: fclean $(NAME)
		$(CC) -o $(TEST) $(SRC) tests/test_setting_up.c lib/my/libmy.a --coverage -lcriterion

tests_run:	unit_tests
		./unit_tests

gcovr: fclean $(NAME)
		gcc -g3 -o $(TEST) $(SRC) tests/test_setting_up.c lib/my/libmy.a --coverage -lcriterion
		rm -f $(OBJ)
		./unit_tests
		gcovr

mr_clean:
		find -name "#*#" -delete
		find -name "*~" -delete
		find -name "*.gcno" -delete
		find -name "*.gcda" -delete
		find -name "a.out" -delete
		find -name "unit_tests" -delete

debug:
	$(CC) $(SRC) setting_up.c
