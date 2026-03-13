#include "s21_cat.h"

#include <getopt.h>

Flags ReadFlags(int argc, char *argv[]) {
  struct option longOption[] = {{"number-nonblank", 0, NULL, 'b'},
                                {"number", 0, NULL, 'n'},
                                {"squeeze-blank", 0, NULL, 's'},
                                {NULL, 0, NULL, 0}};
  int currentFlag = getopt_long(argc, argv, "bevEnstT", longOption, NULL);
  Flags flags = {false, false, false, false, false, false};
  for (; currentFlag != -1;
       currentFlag = getopt_long(argc, argv, "bevEnstT", longOption, NULL)) {
    switch (currentFlag) {
      case 'b':
        flags.numberNonblank = true;
        break;
      case 'e':
        flags.printEndl = true;
        flags.printNonPrintable = true;
        break;
      case 'v':
        flags.printNonPrintable = true;
        break;
      case 'E':
        flags.printEndl = true;
        break;
      case 'n':
        flags.numberAll = true;
        break;
      case 's':
        flags.squeezeBlank = true;
        break;
      case 't':
        flags.showTab = true;
        flags.printNonPrintable = true;
        break;
      case 'T':
        flags.showTab = true;
        break;
      default:
        break;
    }
  }
  return flags;
}

void Cat(int argc, char *argv[], Flags flags) {
  char *table[256];
  CreateAscii(table);
  ChangeAscii(table, flags);
  int globalLineNu = 1;
  int last = '\n';
  for (char **filename = &argv[1], **end = &argv[argc]; filename != end;
       filename++) {
    if (**filename == '-') {
      continue;
    } else {
      FILE *file;
      if ((file = fopen(*filename, "r")) == NULL) {
        break;
      }
      PrintContent(file, table, flags, &globalLineNu, &last);
      fclose(file);
    }
  }
  FreeAscii(table);
}

int main(int argc, char *argv[]) {
  Flags flags = ReadFlags(argc, argv);
  Cat(argc, argv, flags);
  return 0;
}
