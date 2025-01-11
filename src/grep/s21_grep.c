#define _POSIX_C_SOURCE 200809L
#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>

#define OPTIONS_ERROR 1
#define FILE_ERROR 2
#define PATTERN_ERROR 3

typedef struct {
  int e, i, v, c, l, n, h, s, f, o;
  char pattern[10000];
  int pattern_length;
} Argument;

void Grep(int argc, char* argv[], int* error);

int main(int argc, char* argv[]) {
  int error = 0;
  Grep(argc, argv, &error);
  return error;
}

void AppendPattern(Argument* arg, const char* pattern) {
  if (arg->pattern_length != 0) {
    arg->pattern_length += sprintf(arg->pattern + arg->pattern_length, "|");
  }
  arg->pattern_length +=
      sprintf(arg->pattern + arg->pattern_length, "(%s)", pattern);
}

void AddRegFromFile(Argument* arg, const char* filepath, int* error) {
  FILE* file = fopen(filepath, "r");
  if (file == NULL) {
    if (!(arg->s)) {
      fprintf(stderr, "s21_grep: %s: No such file or directory\n", filepath);
      *error = FILE_ERROR;
    }
  } else {
    char* pattern = NULL;
    size_t pattern_memory = 0;
    ssize_t pattern_length = 0;

    while ((pattern_length = getline(&pattern, &pattern_memory, file)) != -1) {
      if ((pattern[pattern_length - 1] == '\n') && (pattern_length > 1))
        pattern[pattern_length - 1] = '\0';
      AppendPattern(arg, pattern);
    }
    free(pattern);
    fclose(file);
  }
}

void ParseArgument(int argc, char* argv[], Argument* arg, int* error) {
  if (*error) return;

  int opt = 0;
  while (((opt = getopt(argc, argv, "e:ivclnhsf:o")) != -1) && !*error) {
    if (opt == '?') {
      fprintf(stderr, "usage: s21_grep [-e:ivclnhs-f:o] [file ...]\n");
      *error = OPTIONS_ERROR;
    } else if (opt == 'e') {
      arg->e = 1;
      AppendPattern(arg, optarg);
    } else if (opt == 'i') {
      arg->i = REG_ICASE;
    } else if (opt == 'v') {
      arg->v = 1;
    } else if (opt == 'c') {
      arg->c = 1;
    } else if (opt == 'l') {
      arg->l = 1;
    } else if (opt == 'n') {
      arg->n = 1;
    } else if (opt == 'h') {
      arg->h = 1;
    } else if (opt == 's') {
      arg->s = 1;
    } else if (opt == 'f') {
      arg->f = 1;
      AddRegFromFile(arg, optarg, error);
    } else if (opt == 'o')
      arg->o = 1;
  }
  if (arg->pattern_length == 0) {
    AppendPattern(arg, argv[optind++]);
  }
}

void PrintMatchedPartsOnly(Argument arg, regex_t* reg, char* line,
                           const char* filepath, ssize_t line_number,
                           size_t files_quantity) {
  regmatch_t match;
  int offset = 0;
  while (((regexec(reg, line + offset, 1, &match, 0)) == 0) &&
         ((line + offset)[match.rm_so] != '\n')) {
    if ((files_quantity > 1) && !arg.h) printf("%s:", filepath);
    if (arg.n) printf("%ld:", line_number);
    for (int i = match.rm_so; i < match.rm_eo; i++) putchar(line[offset + i]);
    putchar('\n');
    offset += match.rm_eo;
  }
}

void PrintLine(const char* line, int line_length) {
  printf("%s", line);
  if (line_length > 0 && line[line_length - 1] != '\n') printf("\n");
}

void PrintFile(Argument arg, FILE* file, const char* filepath, regex_t* reg,
               size_t files_quantity) {
  char* line = NULL;
  size_t line_memory = 0;
  ssize_t line_length = 0;
  size_t line_number = 1;
  size_t matching_lines_count = 0;
  char file_matched = 0;

  while (
      (((line_length = getline(&line, &line_memory, file)) != -1) && !arg.l) ||
      (arg.l && !file_matched && line_length != -1)) {
    int reg_fail = regexec(reg, line, 0, NULL, 0);
    if ((!reg_fail && !arg.v) || (reg_fail && arg.v)) {
      if (arg.l) {
        file_matched = 1;
        printf("%s\n", filepath);
      } else if (arg.c)
        matching_lines_count++;
      else {
        if ((files_quantity > 1) && !arg.h && !arg.o) printf("%s:", filepath);
        if (arg.n && !arg.o) printf("%zu:", line_number);
        if (arg.o)
          PrintMatchedPartsOnly(arg, reg, line, filepath, line_number,
                                files_quantity);
        else
          PrintLine(line, line_length);
      }
    }
    line_number++;
  }
  if (arg.c && !arg.l) {
    if ((files_quantity > 1) && !arg.h) printf("%s:", filepath);
    printf("%zu\n", matching_lines_count);
  }
  free(line);
}

void PrintResult(int argc, char** argv, Argument arg, int* error) {
  if (*error) return;
  regex_t reg;
  if (regcomp(&reg, arg.pattern, REG_EXTENDED | arg.i) != 0) {
    regfree(&reg);
    *error = PATTERN_ERROR;
  } else {
    size_t files_quantity = argc - optind;
    for (int i = optind; i < argc; i++) {
      FILE* file = fopen(argv[i], "r");
      if (file == NULL) {
        !arg.s ? fprintf(stderr, "s21_grep: %s: No such file or directory\n",
                         argv[i])
               : 0;
        *error = FILE_ERROR;
      } else {
        PrintFile(arg, file, argv[i], &reg, files_quantity);
        fclose(file);
      }
    }
  }
  regfree(&reg);
}

void Grep(int argc, char* argv[], int* error) {
  *error = 0;
  Argument arg = {0};
  ParseArgument(argc, argv, &arg, error);
  PrintResult(argc, argv, arg, error);
}
