##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## test Makefile
##

CC	= 	 clang

CFLAGS 	=	-Iinclude/

LDFLAGS  = 	-Llib/my

LDLIBS   = 	-lmy -lm

GFLAGS	=	-lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio

SRC 	=	src/main.c	\
			src/my_radar.c	\
			src/action/analyse_events_game.c	\
			src/action/hash_algo.c	\
			src/action/manage_display.c	\
			src/action/manage_hitbox.c	\
			src/collision/colision_circle_rectangle.c	\
			src/collision/colision_rectangle.c	\
			src/collision/naive_check.c	\
			src/destroy/destroy_all.c	\
			src/destroy/destroy_circle.c	\
			src/destroy/destroy_clock.c	\
			src/destroy/destroy_planes.c	\
			src/destroy/destroy_rectangle.c	\
			src/destroy/destroy_sprite.c	\
			src/destroy/destroy_window.c	\
			src/destroy/free_array.c	\
			src/display/display_background.c	\
			src/display/display_circle.c	\
			src/display/display_game.c	\
			src/display/display_h_flag.c	\
			src/display/display_hash_grid.c	\
			src/display/display_planes.c	\
			src/display/display_rectangle.c	\
			src/display/display_sprite.c	\
			src/display/display_towers.c	\
			src/display/display_usage.c	\
			src/display/draw_nb.c	\
			src/init/init_hash_grid.c	\
			src/init/init_csfml.c	\
			src/init/init_plane.c	\
			src/init/init_tower.c	\
			src/menu/game_menu.c	\
			src/movement/move_plane.c	\
			src/parsing/count_element.c	\
			src/parsing/fill_array.c	\
			src/parsing/read_file.c	\

TEST_SRC	=	src/my_radar.c	\
				src/action/analyse_events_game.c	\
				src/action/hash_algo.c	\
				src/action/manage_display.c	\
				src/action/manage_hitbox.c	\
				src/collision/colision_circle_rectangle.c	\
				src/collision/colision_rectangle.c	\
				src/collision/naive_check.c	\
				src/destroy/destroy_all.c	\
				src/destroy/destroy_circle.c	\
				src/destroy/destroy_clock.c	\
				src/destroy/destroy_planes.c	\
				src/destroy/destroy_rectangle.c	\
				src/destroy/destroy_sprite.c	\
				src/destroy/destroy_window.c	\
				src/destroy/free_array.c	\
				src/display/display_background.c	\
				src/display/display_circle.c	\
				src/display/display_game.c	\
				src/display/display_h_flag.c	\
				src/display/display_hash_grid.c	\
				src/display/display_planes.c	\
				src/display/display_rectangle.c	\
				src/display/display_sprite.c	\
				src/display/display_towers.c	\
				src/display/display_usage.c	\
				src/display/draw_nb.c	\
				src/init/init_hash_grid.c	\
				src/init/init_csfml.c	\
				src/init/init_plane.c	\
				src/init/init_tower.c	\
				src/menu/game_menu.c	\
				src/movement/move_plane.c	\
				src/parsing/count_element.c	\
				src/parsing/fill_array.c	\
				src/parsing/read_file.c	\

OBJ_DIR	=	obj

OBJ	 = 	$(SRC:src/%.c=$(OBJ_DIR)/%.o)

NAME	 = 	my_radar

TEST_NAME	=	unit_tests

RED	=	\033[0;31m

GREEN =	\033[2;32m

CYAN	=	\033[1;36m

BLUE	=	\033[0;34m

WHITE	=	\033[0;37m

NC	=	\033[0m

all: 	$(NAME)

$(NAME):	$(OBJ)
	@make --no-print-directory display_complete param="Compilation"
	@make --no-print-directory -C lib/my/
	@make --no-print-directory display_complete param="Lib"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	@($(CC) $(CFLAGS) -c $< -o $@ && echo "${CYAN}[ OK ]${WHITE} $< ${NC}") || (echo "${RED}[ KO ]${WHITE} $< ${NC}" && exit 1)

.NOTPARALLEL: debug
debug: CFLAGS += -g
debug: $(OBJ)
	@make --no-print-directory display_complete param="Compilation"
	@make --no-print-directory -C lib/my/
	@make --no-print-directory display_complete param="Lib"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: codingstyle
codingstyle: CC = epiclang
codingstyle: CFLAGS += -Wall -Wextra -Werror
codingstyle: fclean $(OBJ)
	@make --no-print-directory display_complete param="Compilation"
	@make --no-print-directory -C lib/my/
	@make --no-print-directory display_complete param="Lib"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: fanalyzer
fanalyzer: CC = gcc -fanalyzer
fanalyzer: fclean $(OBJ)
	@make --no-print-directory display_complete param="Compilation"
	@make --no-print-directory -C lib/my/
	@make --no-print-directory display_complete param="Lib"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: sudo
sudo:	$(NAME)
	@sudo chown root $(NAME)
	@sudo chmod +s $(NAME)
	@make --no-print-directory display_complete param="Perm"

.NOTPARALLEL: unit_tests
unit_tests: CC = gcc
unit_tests: $(OBJ) $(NAME)
	@$(CC) -o $(TEST_NAME) $(TEST_SRC) test/unit_test.c $(CFLAGS) $(LDFLAGS) $(LDLIBS) $(GFLAGS) --coverage -lcriterion
	@make --no-print-directory display_complete param="Unit test"

.NOTPARALLEL: tests_run
tests_run: CC = gcc
tests_run: $(OBJ) $(NAME) unit_tests
	@./$(TEST_NAME)
	@make --no-print-directory display_complete param="Test run"

.NOTPARALLEL: coverage
coverage: CC = gcc
coverage: tests_run
	gcovr .
	@make --no-print-directory display_complete param="Coverage"

clean:
	@rm -rf $(OBJ_DIR)
	@make clean --no-print-directory -C lib/my/
	@make --no-print-directory display_complete param="Clean"

fclean: clean
	@rm -rf $(NAME)
	@rm -rf ./$(NAME)
	@rm -f *.gcno
	@rm -f *.gcda
	@rm -f $(TEST_NAME)
	@make fclean --no-print-directory -C lib/my
	@make --no-print-directory display_complete param="Fclean"

display_complete:
	@echo "${BLUE}=======================${NC}"
	@echo "${CYAN}$(param) complete${NC}"
	@echo "${BLUE}=======================${NC}"

.NOTPARALLEL: re
re: 	fclean all

.PHONY: all debug codingstyle clean fclean re sudo