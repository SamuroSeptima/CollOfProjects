#include "grep_fu.h"

void GrepOutput(FILE *file, Flags *flags, regex_t *preg, char *filename) {
  char *line = NULL;
  size_t length = 0, lineCount = 1, matchCount = 0;
  regmatch_t match;

  while (getline(&line, &length, file) != -1) {
    int exec_status = regexec(preg, line, 0, &match, 0);
    int normalState = (exec_status == 0 && !flags->invert);
    int invertState = (flags->invert && exec_status != 0);
    int invertAndOnlyMatch = (flags->invert && flags->onlyMatchedParts);

    if (normalState || invertState) {
      if (!flags->numberOfMatch && !flags->nameOfFile) {
        if (!flags->noPrinFile && !invertAndOnlyMatch) {
          PrintLine(filename);
          putchar(':');
        }
        if (flags->printNumberOfLine && !invertAndOnlyMatch) {
          printf("%ld:", lineCount);
        }
        if (!flags->onlyMatchedParts) {
          PrintLine(line);
          if (line[strlen(line) - 1] != '\n') {
            putchar('\n');
          }
        } else if (!flags->invert) {
          OnlyMatch(preg, line, flags, filename, lineCount);
        }
      }
      matchCount++;
      if (flags->nameOfFile) {
        break;
      }
    }
    lineCount++;
  }
  if (flags->numberOfMatch) {
    if (!flags->noPrinFile && !flags->nameOfFile) {
      PrintLine(filename);
      putchar(':');
    }
    if (!flags->nameOfFile) {
      printf("%ld\n", matchCount);
    }
  }
  if (flags->nameOfFile && matchCount > 0) {
    PrintLine(filename);
    putchar('\n');
  }
  free(line);
}

void Grep(int argc, char *argv[], Flags *flags) {
  regex_t preg;

  if (regcomp(&preg, flags->pattern, flags->regex_flag) != 0) {
    perror("CompileError");
    exit(1);
  }

  for (int i = optind; i < argc; i++) {
    if (argv[i][0] == '-') {
      continue;
    }
    FILE *file = fopen(argv[i], "r");
    if (file == NULL) {
      if (!flags->noErrorNotExists) {
        char err[strlen(argv[i]) + 6];
        sprintf(err, "grep: %s", argv[i]);
        perror(err);
      }
      if (i != argc - 1) {
        continue;
      }
      fclose(file);
      exit(1);
    }
    GrepOutput(file, flags, &preg, argv[i]);
    fclose(file);
  }

  free(flags->pattern);
  regfree(&preg);
}

int main(int argc, char *argv[]) {
  Flags flags = ReadFlags(argc, argv);
  Grep(argc, argv, &flags);
  return 0;
}
