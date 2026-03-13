#ifndef GREP_H
#define GREP_H

#include "grep_fu.h"

void GrepOutput(FILE *file, Flags *flags, regex_t *preg, char *filename);
void Grep(int argc, char *argv[], Flags *flags);

#endif
