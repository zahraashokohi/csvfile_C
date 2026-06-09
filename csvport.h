#ifndef CSV_PORT_H
#define CSV_PORT_H

#include <stdint.h>

#ifdef STM32_PLATFORM
#include "fatfs.h"
typedef FIL CSV_FILE;
#else
#include <stdio.h>
typedef FILE CSV_FILE;
#endif

CSV_FILE* csv_open(const char *path, const char *mode);
int csv_close(CSV_FILE *file);
int csv_write(CSV_FILE *file, const char *str);
int csv_readline(CSV_FILE *file, char *buffer, int maxlen);

#endif
