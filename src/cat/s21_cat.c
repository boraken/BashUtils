#define _POSIX_C_SOURCE 200809L
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

#define OPTIONS_ERROR 1
#define FILE_ERROR 2

typedef struct {
  int b, n, s, E, T, v;
} Argument;

void Cat(int argc, char* argv[], int* error);

int main(int argc, char* argv[]) {
  int error = 0;
  Cat(argc, argv, &error);
  return error;
}

void ParseArgument(int argc, char* argv[], Argument* arg, int* error) {
  if (*error) return;

  struct option long_options[] = {{"number-nonblank", no_argument, NULL, 'b'},
                                  {"number", no_argument, NULL, 'n'},
                                  {"squeeze-blank", no_argument, NULL, 's'},
                                  {0, 0, 0, 0}};
  int opt = 0;
  while ((opt = getopt_long(argc, argv, "beEnstT", long_options, 0)) != -1 &&
         !*error) {
    if (opt == '?') {
      fprintf(stderr, "usage: s21_cat [-benst] [file ...]\n");
      *error = OPTIONS_ERROR;
    } else if (opt == 'b')
      arg->b = 1;
    else if (opt == 'e') {
      arg->E = 1;
      arg->v = 1;
    } else if (opt == 'E')
      arg->E = 1;
    else if (opt == 'n')
      arg->n = 1;
    else if (opt == 's')
      arg->s = 1;
    else if (opt == 't') {
      arg->T = 1;
      arg->v = 1;
    } else if (opt == 'T')
      arg->T = 1;
  }
}

void Printv(char ch) {
  int wide_flag = 0;
  if (((ch >> 7) & 1) == 1) {
    ch &= 0x7F;
    printf("M-");
    wide_flag = 1;
  }
  if (ch == 127) {
    printf("^?");
  } else if (ch <= 31) {
    printf("^%c", (ch + 64));
    if (ch == '\n' && !wide_flag) putchar('\n');
  } else
    putchar(ch);
}

void PrintLine(const Argument* arg, const char* line, int line_length) {
  for (int i = 0; i < line_length; i++) {
    if (arg->T && line[i] == '\t')
      printf("^I");
    else if (arg->E && line[i] == '\n')
      printf("$\n");
    else if (arg->v && (line[i] != '\t') && (line[i] != '\n'))
      Printv(line[i]);
    else
      putchar(line[i]);
  }
}

void PrintLineNumber(const Argument* arg, char* line, size_t* line_number,
                     size_t file_line_number, char prev_line_endchar) {
  if ((arg->n || arg->b) && file_line_number == 1 &&
      prev_line_endchar != '\n') {
  } else if (arg->b) {
    if (line[0] != '\n') {
      printf("%6zu\t", *line_number);
      (*line_number)++;
    }
  } else if (arg->n) {
    printf("%6zu\t", *line_number);
    (*line_number)++;
  }
}

void PrintFile(const Argument* arg, FILE* file, size_t* line_number,
               char* prev_line_endchar) {
  char* line = NULL;
  size_t line_memory = 0;
  size_t line_empty_number = 0;
  ssize_t line_length = 0;

  for (size_t file_line_number = 1;
       ((line_length = getline(&line, &line_memory, file)) != -1);
       file_line_number++) {
    if (line[0] == '\n')
      line_empty_number++;
    else
      line_empty_number = 0;
    if (arg->s && line_empty_number > 1) {
    } else {
      PrintLineNumber(arg, line, line_number, file_line_number,
                      *prev_line_endchar);
      PrintLine(arg, line, line_length);
    }
    *prev_line_endchar = line[line_length - 1];
  }
  free(line);
}

void PrintResult(const Argument* arg, int argc, char* argv[], int* error) {
  if (*error) return;
  size_t line_number = 1;
  char prev_line_endchar = '\n';

  for (; optind < argc; optind++) {
    FILE* file = fopen(argv[optind], "r");
    if (file == NULL) {
      fprintf(stderr, "s21_cat: %s: No such file or directory\n", argv[optind]);
      *error = FILE_ERROR;
    } else {
      PrintFile(arg, file, &line_number, &prev_line_endchar);
      fclose(file);
    }
  }
}

void Cat(int argc, char* argv[], int* error) {
  *error = 0;
  Argument arg = {0};
  ParseArgument(argc, argv, &arg, error);
  PrintResult(&arg, argc, argv, error);
}
