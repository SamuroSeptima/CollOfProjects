#include "ascii.h"

void CreateAscii(char *ascii_table[static 256]) {
  ;
  for (int i = 0; i < 256; i++) {
    ascii_table[i] = (char *)malloc(3 * sizeof(char));
    sprintf(ascii_table[i], "%c", i);
  }
}

void PrintContent(FILE *file, char *ascii[static 256], Flags flags, int *lineNu,
                  int *last) {
  int ch, subch, emptyLines = 0, count = 0;

  while ((ch = getc(file)) != EOF && file != NULL) {
    count = 0;
    if (flags.squeezeBlank) {
      if (ch == '\n' && *last == '\n') {
        if (emptyLines) {
          continue;
        }
        emptyLines = 1;
      } else {
        emptyLines = 0;
      }
    }
    if (flags.numberNonblank) {
      if (*last == '\n' && ch != '\n') {
        printf("%6i\t", (*lineNu)++);
      }
    } else if (flags.numberAll) {
      if (*last == '\n') {
        printf("%6i\t", (*lineNu)++);
      }
    }

    subch = ascii[ch][0];
    while (subch != '\0') {
      putchar(subch);
      subch = ascii[ch][++count];
    }
    if (ascii[ch][0] == '\0') {
      putchar(subch);
    }
    *last = ch;
  }
}

void FreeAscii(char *ascii_table[static 256]) {
  for (int i = 0; i < 256; i++) {
    free(ascii_table[i]);
  }
}

void ChangeAscii(char *ascii_table[static 256], const Flags flags) {
  char ch;
  if (flags.showTab) {
    ch = '\t';
    free(ascii_table[(int)ch]);
    ascii_table[(int)ch] = strcpy(malloc(strlen("^I") + 1), "^I");
  }
  if (flags.printEndl) {
    ch = '\n';
    free(ascii_table[(int)ch]);
    ascii_table[(int)ch] = strcpy(malloc(strlen("$\n") + 1), "$\n");
  }

  if (flags.printNonPrintable) {
    char str[5];
    for (int i = 0; i < 32; i++) {
      if (i != 9 && i != 10) {
        sprintf(str, "^%c", i + 64);
        free(ascii_table[i]);
        ascii_table[i] = strcpy(malloc(strlen(str) + 1), str);
      }
    }
    free(ascii_table[127]);
    ascii_table[127] = strcpy(malloc(strlen("^?") + 1), "^?");
    for (int i = 128; i < 150; i++) {
      sprintf(str, "M-^%c", i - 64);
      free(ascii_table[i]);
      ascii_table[i] = strcpy(malloc(strlen(str) + 1), str);
    }
  }
}
