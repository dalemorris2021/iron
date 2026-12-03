#ifndef IRON_LINES_H
#define IRON_LINES_H

#include <stdlib.h>

typedef struct {
    size_t length;
    size_t capacity;
    int *lines;
    size_t *counts;
} Lines;

Lines Lines_new(void);
void Lines_delete(Lines *lines);
void Lines_write(Lines *lines, int line);
int Lines_get_count(Lines lines, int line);

#endif // IRON_LINES_H
