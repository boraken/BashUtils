SHELL := /bin/bash
CC := gcc
C_FLAGS := -Wall -Werror -Wextra -pedantic -std=c11
C_FLAGS_TEST := -g -O0 $(C_FLAGS)
FILE := s21_cat_test.txt
FILE_SHORT := s21_cat_test_short.txt
FILE_WIDE := s21_cat_test_wide.txt ../../README_RUS.md
FILE_WRONG := s21_cat_test_wide.tx
UNAME_S := $(shell uname -s)

all: clean s21_cat

ifeq ($(UNAME_S), Linux)
test: clean test.out
	@echo
	@echo VALGRIND TEST:
	@echo
	valgrind --track-origins=yes --tool=memcheck --leak-check=full --show-leak-kinds=all ./test.out -tsbn $(FILE_SHORT)
	@echo
	@echo VALGRIND TEST FINISHED_____________________________________________________________
	@echo
	@echo MAIN TEST SET:
	@echo
	diff <(./test.out $(FILE_WIDE)) <(cat $(FILE_WIDE))
	diff <(./test.out -e $(FILE_WIDE)) <(cat -e $(FILE_WIDE))
	diff <(./test.out -E $(FILE_WIDE)) <(cat -E $(FILE_WIDE))
	diff <(./test.out -t $(FILE_WIDE)) <(cat -t $(FILE_WIDE))
	diff <(./test.out -T $(FILE_WIDE)) <(cat -T $(FILE_WIDE))
	diff <(./test.out -s $(FILE_WIDE)) <(cat -s $(FILE_WIDE))
	diff <(./test.out --squeeze-blank $(FILE_WIDE)) <(cat -s $(FILE_WIDE))
	diff <(./test.out -n $(FILE_WIDE)) <(cat -n $(FILE_WIDE))
	diff <(./test.out --number $(FILE_WIDE)) <(cat -n $(FILE_WIDE))
	diff <(./test.out -b $(FILE_WIDE)) <(cat -b $(FILE_WIDE))
	diff <(./test.out --number-nonblank $(FILE_WIDE)) <(cat -b $(FILE_WIDE))
	diff <(./test.out -etsnb $(FILE_WIDE)) <(cat -bestn $(FILE_WIDE))
	diff <(./test.out -etsbn $(FILE) $(FILE_WIDE)) <(cat -etsbn $(FILE) $(FILE_WIDE))
	diff <(./test.out -etsbnQ $(FILE_WIDE)) <(cat -etsbnQ $(FILE_WIDE))
	diff <(./test.out -etsbn $(FILE_WIDE) $(FILE_WRONG)) <(cat -etsbn $(FILE_WIDE) $(FILE_WRONG))
	@echo
	@echo MAIN TEST FINISHED____________________________________________________________
	@echo
else ifeq ($(UNAME_S), Darwin)
test: clean test.out
	@echo
	@echo LEAKS TEST:
	@echo
	leaks -atExit -- ./test.out -tsbn $(FILE_SHORT) 2>/dev/null | grep -e leaked -e test.out || true
	@echo
	@echo LEAKS TEST FINISHED___________________________________________________________
	@echo
	@echo MAIN TEST SET:
	@echo
	diff <(./test.out $(FILE)) <(cat $(FILE))
	diff <(./test.out -e $(FILE)) <(cat -e $(FILE))
	diff <(./test.out -t $(FILE)) <(cat -t $(FILE))
	diff <(./test.out -s $(FILE)) <(cat -s $(FILE))
	diff <(./test.out --squeeze-blank $(FILE)) <(cat -s $(FILE))
	diff <(./test.out -n $(FILE)) <(cat -n $(FILE))
	diff <(./test.out --number $(FILE)) <(cat -n $(FILE))
	diff <(./test.out -b $(FILE)) <(cat -b $(FILE))
	diff <(./test.out --number-nonblank $(FILE)) <(cat -b $(FILE))
	diff <(./test.out -tsbn $(FILE)) <(cat -stbn $(FILE))
	diff <(./test.out -s $(FILE) $(FILE_WIDE)) <(cat -s $(FILE) $(FILE_WIDE))
	diff <(./test.out -tsbnQ $(FILE)) <(cat -tsbnQ $(FILE))
	diff <(./test.out -tsbn $(FILE) $(FILE_WRONG)) <(cat -tsbn $(FILE) $(FILE_WRONG))
	@echo
	@echo MAIN TEST FINISHED____________________________________________________________
	@echo
endif

s21_cat:
	$(CC) $(C_FLAGS) s21_cat.c -o $@
test.out:
	$(CC) $(C_FLAGS_TEST) s21_cat.c -o $@
clean:
	rm -rf *.dSYM *.out s21_cat
.PHONY: all s21_cat test.out test clean
