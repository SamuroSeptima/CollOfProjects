#ifndef GREP_FU
#define GREP_FU

#define _GNU_SOURCE

#include <errno.h>
#include <getopt.h>
#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct flags {
  int regex_flag;
  int invert;
  int numberOfMatch;
  int nameOfFile;
  int printNumberOfLine;
  int noPrinFile;
  int noErrorNotExists;
  int patternFromFile;
  int onlyMatchedParts;
  int extended;

  char *pattern;
  int pattern_len;
} Flags;

Flags ReadFlags(int argc, char *argv[]);
void PrintLine(char *line);
void AddPattern(Flags *flags, char *pattern);
void FilePattern(Flags *flag, char *filename);
void OnlyMatch(regex_t *preg, char *line, Flags *flags, char *filename,
               int lineCount);

#endif
