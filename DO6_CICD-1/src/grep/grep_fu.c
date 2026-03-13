#include "s21_grep.h"

Flags ReadFlags(int argc, char *argv[]) {
  Flags flags = {0};
  flags.regex_flag |= REG_EXTENDED;
  int currentFlag = getopt_long(argc, argv, "e:ivclnhsf:o", NULL, NULL);
  for (; currentFlag != -1;
       currentFlag = getopt_long(argc, argv, "e:ivclnhsf:o", NULL, NULL)) {
    switch (currentFlag) {
      case 'e':
        flags.extended = 1;
        AddPattern(&flags, optarg);
        break;
      case 'i':
        flags.regex_flag |= REG_ICASE;
        break;
      case 'v':
        flags.invert = 1;
        break;
      case 'c':
        flags.numberOfMatch = 1;
        break;
      case 'l':
        flags.nameOfFile = 1;
        break;
      case 'n':
        flags.printNumberOfLine = 1;
        break;
      case 'h':
        flags.noPrinFile = 1;
        break;
      case 's':
        flags.noErrorNotExists = 1;
        break;
      case 'f':
        flags.patternFromFile = 1;
        FilePattern(&flags, optarg);
        break;
      case 'o':
        flags.onlyMatchedParts = 1;
        break;
    }
  }
  if (flags.pattern_len == 0) {
    AddPattern(&flags, argv[optind++]);
  }
  if (argc - optind == 1 || argc - optind == 0) {
    flags.noPrinFile = 1;
  }
  return flags;
}

void PrintLine(char *line) {
  for (size_t i = 0; i < strlen(line); i++) {
    putchar(line[i]);
  }
}

void AddPattern(Flags *flags, char *cur_pattern) {
  if (flags->pattern_len == 0) {
    flags->pattern = (char *)malloc((strlen(cur_pattern) + 3) * sizeof(char));
    flags->pattern_len += sprintf(flags->pattern, "(%s)", cur_pattern);
  } else {
    flags->pattern = (char *)realloc(
        flags->pattern,
        (strlen(cur_pattern) * sizeof(char) + flags->pattern_len + 4));
    flags->pattern_len +=
        sprintf(flags->pattern + flags->pattern_len, "|(%s)", cur_pattern);
  }
}

void FilePattern(Flags *flags, char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    if (!flags->noErrorNotExists) {
      char err[strlen(filename) + 6];
      sprintf(err, "grep: %s", filename);
      perror(err);
    }
    exit(1);
  }

  char *line = NULL;
  size_t lentgh = 0;

  while (getline(&line, &lentgh, file) != -1) {
    lentgh = strlen(line);
    if (line[lentgh - 1] == '\n') {
      line[lentgh - 1] = '\0';
    }
    AddPattern(flags, line);
  }
  free(line);
  fclose(file);
}

void OnlyMatch(regex_t *preg, char *line, Flags *flags, char *filename,
               int lineCount) {
  regmatch_t match_in_line;
  int exec_status = regexec(preg, line, 1, &match_in_line, 0);
  int firstIn = 0;
  if (exec_status == 0 && !flags->invert) {
    while (exec_status == 0) {
      if (flags->printNumberOfLine && firstIn) {
        printf("%d:", lineCount);
      }
      firstIn = 1;
      for (int i = match_in_line.rm_so; i < match_in_line.rm_eo; i++) {
        putchar(line[i]);
      }
      putchar('\n');
      line += match_in_line.rm_eo;
      exec_status = regexec(preg, line, 1, &match_in_line, 0);
      if (!flags->noPrinFile && exec_status == 0) {
        PrintLine(filename);
        putchar(':');
      }
    }
  }
}
