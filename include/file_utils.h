
#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stddef.h>

int file_read_to_std(const char *filePath);
int file_load(const char *filePath, char **content, size_t *length);
int file_load_numbers(const char *filePath, int **numbers, size_t *length);

#endif // FILE_UTILS_H
