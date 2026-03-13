#ifndef ASCII_H
#define ASCII_H
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct flags {
  bool numberNonblank;
  bool printEndl;
  bool numberAll;
  bool squeezeBlank;
  bool showTab;
  bool printNonPrintable;
} Flags;

void CreateAscii(char *ascii_table[static 256]);
void PrintContent(FILE *file, char *ascii[static 256], Flags flags, int *lineNu,
                  int *last);
void FreeAscii(char *ascii_table[static 256]);
void ChangeAscii(char *ascii_table[static 256], const Flags flags);

#endif