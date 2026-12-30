##
## EPITECH PROJECT, 2025
## my_radar
## File description:
## Makefile
##

NAME = my_radar

CC = clang

SRCS = ./src/main.c \
	./src/**/*.c \
	./src/**/**/*.c

LIBS_CSFML = -lcsfml-audio -lcsfml-graphics -lcsfml-system -lcsfml-window

LIBS_UTILS = -lm

CFLAGS = -I./include/ -Wall -Wextra -Werror -g3

TEST_FLAGS = -I./includes/ ./tests/*.c -lcriterion --coverage

TEST_SRC =

UNIT_TESTS = unit_tests

all : $(NAME)

$(NAME) : $(SRCS)

	$(CC) -o $(NAME) $(SRCS) $(CFLAGS) $(LIBS_CSFML) $(LIBS_UTILS)

ALL_GOALS := $(MAKECMDGOALS)

ARGS := $(subst $(word 1, $(ALL_GOALS)), , $(ALL_GOALS))

mem_leaks :
	valgrind ./$(NAME) $(ARGS)

unit_tests : fclean all

	$(CC) -o $(UNIT_TESTS) $(TEST_SRC) $(TEST_FLAGS)

tests_run : unit_tests

	./$(UNIT_TESTS)

clean :

	rm -f *.o *.gcno *.gcda *.gcov $(UNIT_TESTS)

fclean : clean

	rm -f $(NAME)

re : fclean all
