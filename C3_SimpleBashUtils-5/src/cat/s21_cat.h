#ifndef CAT_H
#define CAT_H
#include "ascii.h"

Flags ReadFlags(int argc, char *argv[]);
void Cat(int argc, char *argv[], Flags flags);

#endif