SHELL := /bin/bash
CC := gcc
C_FLAGS := -Wall -Werror -Wextra -pedantic -std=c11
C_FLAGS_TEST := -g -O0 $(C_FLAGS)
FILES =s21_grep.c s21_grep_test2.txt
FILE =s21_grep_test.txt
FILE_SHORT := s21_grep_test_short.txt
UNAME_S := $(shell uname -s)

all: s21_grep

ifeq ($(UNAME_S), Linux)
test: clean test_mac test_ubuntu
	@echo
	@echo VALGRIND TEST:
	@echo
	valgrind --track-origins=yes --tool=memcheck --leak-check=full --show-leak-kinds=all ./test.out -hf patterns.txt $(FILE_SHORT)
	@echo
	@echo VALGRIND TEST FINISHED__________________________________________________________
else ifeq ($(UNAME_S), Darwin)
test: clean test_mac
	@echo
	@echo LEAKS TEST:
	@echo
	leaks -atExit -- ./test.out -hf patterns.txt $(FILE_SHORT) 2>/dev/null | grep -e leaked -e test.out || true
	@echo
	@echo LEAKS TEST FINISHED_____________________________________________________________
endif

s21_grep:
	$(CC) $(C_FLAGS) s21_grep.c -o $@
test.out:
	$(CC) $(C_FLAGS_TEST) s21_grep.c -o $@
test_mac: test.out
	@echo
	@echo MAIN TEST SET MAC:
	@echo
	-diff <(./test.out he $(FILE)) <(grep he $(FILE))
	-diff <(./test.out -e he $(FILE)) <(grep -e he $(FILE))
	-diff <(./test.out -ie he $(FILE)) <(grep -ie he $(FILE))
	-diff <(./test.out -ve he $(FILE)) <(grep -ve he $(FILE))
	-diff <(./test.out -ce he $(FILE)) <(grep -ce he $(FILE))
	-diff <(./test.out -le he $(FILE)) <(grep -le he $(FILE))
	-diff <(./test.out -ne he $(FILE)) <(grep -ne he $(FILE))
	-diff <(./test.out -he he $(FILE)) <(grep -he he $(FILE))
	-diff <(./test.out -se he $(FILE)) <(grep -se he $(FILE))
	-diff <(./test.out -oe he $(FILE)) <(grep -oe he $(FILE))

	-diff <(./test.out -i he $(FILE)) <(grep -i he $(FILE))
	-diff <(./test.out -iv he $(FILE)) <(grep -iv he $(FILE))
	-diff <(./test.out -ic he $(FILE)) <(grep -ic he $(FILE))
	-diff <(./test.out -il he $(FILE)) <(grep -il he $(FILE))
	-diff <(./test.out -in he $(FILE)) <(grep -in he $(FILE))
	-diff <(./test.out -ih he $(FILE)) <(grep -ih he $(FILE))
	-diff <(./test.out -is he $(FILE)) <(grep -is he $(FILE))
	-diff <(./test.out -io he $(FILE)) <(grep -io he $(FILE))

	-diff <(./test.out -v he $(FILE)) <(grep -v he $(FILE))
	-diff <(./test.out -vc he $(FILE)) <(grep -vc he $(FILE))
	-diff <(./test.out -vl he $(FILE)) <(grep -vl he $(FILE))
	-diff <(./test.out -vn he $(FILE)) <(grep -vn he $(FILE))
	-diff <(./test.out -vh he $(FILE)) <(grep -vh he $(FILE))
	-diff <(./test.out -vs he $(FILE)) <(grep -vs he $(FILE))

	-diff <(./test.out -c he $(FILE)) <(grep -c he $(FILE))
	-diff <(./test.out -cn he $(FILE)) <(grep -cn he $(FILE))
	-diff <(./test.out -ch he $(FILE)) <(grep -ch he $(FILE))
	-diff <(./test.out -cs he $(FILE)) <(grep -cs he $(FILE))
	-diff <(./test.out -co he $(FILE)) <(grep -co he $(FILE))
	
	-diff <(./test.out -l he $(FILE)) <(grep -l he $(FILE))
	-diff <(./test.out -ln he $(FILE)) <(grep -ln he $(FILE))
	-diff <(./test.out -lh he $(FILE)) <(grep -lh he $(FILE))
	-diff <(./test.out -ls he $(FILE)) <(grep -ls he $(FILE))
	-diff <(./test.out -lo he $(FILE)) <(grep -lo he $(FILE))
	
	-diff <(./test.out -n he $(FILE)) <(grep -n he $(FILE))
	-diff <(./test.out -nh he $(FILE)) <(grep -nh he $(FILE))
	-diff <(./test.out -ns he $(FILE)) <(grep -ns he $(FILE))
	-diff <(./test.out -no he $(FILE)) <(grep -no he $(FILE))

	-diff <(./test.out -h he $(FILE)) <(grep -h he $(FILE))
	-diff <(./test.out -hs he $(FILE)) <(grep -hs he $(FILE))
	-diff <(./test.out -ho he $(FILE)) <(grep -ho he $(FILE))

	-diff <(./test.out -s he $(FILE)) <(grep -s he $(FILE))
	-diff <(./test.out -so he $(FILE)) <(grep -so he $(FILE))

	-diff <(./test.out -f patterns.txt $(FILE)) <(grep -f patterns.txt $(FILE))
	-diff <(./test.out -if patterns.txt $(FILE)) <(grep -if patterns.txt $(FILE))
	-diff <(./test.out -vf patterns.txt $(FILE)) <(grep -vf patterns.txt $(FILE))
	-diff <(./test.out -cf patterns.txt $(FILE)) <(grep -cf patterns.txt $(FILE))
	-diff <(./test.out -lf patterns.txt $(FILE)) <(grep -lf patterns.txt $(FILE))
	-diff <(./test.out -nf patterns.txt $(FILE)) <(grep -nf patterns.txt $(FILE))
	-diff <(./test.out -hf patterns.txt $(FILE)) <(grep -hf patterns.txt $(FILE))
	-diff <(./test.out -sf patterns.txt $(FILE)) <(grep -sf patterns.txt $(FILE))

	-diff <(./test.out -o he $(FILE)) <(grep -o he $(FILE))

	-diff <(./test.out he $(FILES)) <(grep he $(FILES))
	-diff <(./test.out -e he $(FILES)) <(grep -e he $(FILES))
	-diff <(./test.out -ie he $(FILES)) <(grep -ie he $(FILES))
	-diff <(./test.out -ve he $(FILES)) <(grep -ve he $(FILES))
	-diff <(./test.out -ce he $(FILES)) <(grep -ce he $(FILES))
	-diff <(./test.out -le he $(FILES)) <(grep -le he $(FILES))
	-diff <(./test.out -ne he $(FILES)) <(grep -ne he $(FILES))
	-diff <(./test.out -he he $(FILES)) <(grep -he he $(FILES))
	-diff <(./test.out -se he $(FILES)) <(grep -se he $(FILES))
	-diff <(./test.out -oe he $(FILES)) <(grep -oe he $(FILES))

	-diff <(./test.out -i he $(FILES)) <(grep -i he $(FILES))
	-diff <(./test.out -iv he $(FILES)) <(grep -iv he $(FILES))
	-diff <(./test.out -ic he $(FILES)) <(grep -ic he $(FILES))
	-diff <(./test.out -il he $(FILES)) <(grep -il he $(FILES))
	-diff <(./test.out -in he $(FILES)) <(grep -in he $(FILES))
	-diff <(./test.out -ih he $(FILES)) <(grep -ih he $(FILES))
	-diff <(./test.out -is he $(FILES)) <(grep -is he $(FILES))
	-diff <(./test.out -io he $(FILES)) <(grep -io he $(FILES))

	-diff <(./test.out -v he $(FILES)) <(grep -v he $(FILES))
	-diff <(./test.out -vc he $(FILES)) <(grep -vc he $(FILES))
	-diff <(./test.out -vl he $(FILES)) <(grep -vl he $(FILES))
	-diff <(./test.out -vn he $(FILES)) <(grep -vn he $(FILES))
	-diff <(./test.out -vh he $(FILES)) <(grep -vh he $(FILES))
	-diff <(./test.out -vs he $(FILES)) <(grep -vs he $(FILES))

	-diff <(./test.out -c he $(FILES)) <(grep -c he $(FILES))
	-diff <(./test.out -cn he $(FILES)) <(grep -cn he $(FILES))
	-diff <(./test.out -ch he $(FILES)) <(grep -ch he $(FILES))
	-diff <(./test.out -cs he $(FILES)) <(grep -cs he $(FILES))
	-diff <(./test.out -co he $(FILES)) <(grep -co he $(FILES))
	
	-diff <(./test.out -l he $(FILES)) <(grep -l he $(FILES))
	-diff <(./test.out -ln he $(FILES)) <(grep -ln he $(FILES))
	-diff <(./test.out -lh he $(FILES)) <(grep -lh he $(FILES))
	-diff <(./test.out -ls he $(FILES)) <(grep -ls he $(FILES))
	-diff <(./test.out -lo he $(FILES)) <(grep -lo he $(FILES))
	
	-diff <(./test.out -n he $(FILES)) <(grep -n he $(FILES))
	-diff <(./test.out -nh he $(FILES)) <(grep -nh he $(FILES))
	-diff <(./test.out -ns he $(FILES)) <(grep -ns he $(FILES))
	-diff <(./test.out -no he $(FILES)) <(grep -no he $(FILES))

	-diff <(./test.out -h he $(FILES)) <(grep -h he $(FILES))
	-diff <(./test.out -hs he $(FILES)) <(grep -hs he $(FILES))
	-diff <(./test.out -ho he $(FILES)) <(grep -ho he $(FILES))

	-diff <(./test.out -s he $(FILES)) <(grep -s he $(FILES))
	-diff <(./test.out -so he $(FILES)) <(grep -so he $(FILES))

	-diff <(./test.out -f patterns.txt $(FILES)) <(grep -f patterns.txt $(FILES))
	-diff <(./test.out -if patterns.txt $(FILES)) <(grep -if patterns.txt $(FILES))
	-diff <(./test.out -vf patterns.txt $(FILES)) <(grep -vf patterns.txt $(FILES))
	-diff <(./test.out -cf patterns.txt $(FILES)) <(grep -cf patterns.txt $(FILES))
	-diff <(./test.out -lf patterns.txt $(FILES)) <(grep -lf patterns.txt $(FILES))
	-diff <(./test.out -nf patterns.txt $(FILES)) <(grep -nf patterns.txt $(FILES))
	-diff <(./test.out -hf patterns.txt $(FILES)) <(grep -hf patterns.txt $(FILES))
	-diff <(./test.out -sf patterns.txt $(FILES)) <(grep -sf patterns.txt $(FILES))

	-diff <(./test.out -o he $(FILES)) <(grep -o he $(FILES))
	@echo
	@echo MAIN TEST MAC FINISHED____________________________________________________________
	@echo
test_ubuntu: test.out
	@echo
	@echo MAIN TEST SET UBUNTU:
	@echo
	-diff <(./test.out -vo he $(FILE)) <(grep -vo he $(FILE))
	-diff <(./test.out -cl he $(FILE)) <(grep -cl he $(FILE))
	-diff <(./test.out -of patterns.txt $(FILE)) <(grep -of patterns.txt $(FILE))
	-diff <(./test.out -vo he $(FILES)) <(grep -vo he $(FILES))
	-diff <(./test.out -cl he $(FILES)) <(grep -cl he $(FILES))
	-diff <(./test.out -of patterns.txt $(FILES)) <(grep -of patterns.txt $(FILES))
	@echo
	@echo MAIN TEST UBUNTU FINISHED____________________________________________________________
	@echo
clean:
	rm -rf *.dSYM *.out s21_grep
.PHONY: all s21_grep test.out test clean
