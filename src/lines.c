#include <stdlib.h>

#include "lines.h"
#include "memory.h"

Lines Lines_new(void) {
    return (Lines){
        .length = 0,
        .capacity = 0,
        .lines = NULL,
        .counts = NULL,
    };
}

void Lines_delete(Lines *lines) {
    FREE_ARRAY(int, lines->lines, lines->capacity);
    FREE_ARRAY(size_t, lines->counts, lines->capacity);
    lines->lines = NULL;
    lines->counts = NULL;
}

void Lines_write(Lines *lines, int line) {
    /* increment count for line number if it matches `line` */
    for (int i = 0; i < (int)lines->length; i++) {
        if (lines->lines[i] == line) {
            lines->counts[i]++;
            return;
        }
    }

    /* otherwise add new entry with count 1 */
    if (lines->capacity <= lines->length) {
        size_t old_capacity = lines->capacity;
        lines->capacity = GROW_CAPACITY(lines->capacity);
        lines->lines = GROW_ARRAY(int, lines->lines, old_capacity, lines->capacity);
        lines->counts = GROW_ARRAY(size_t, lines->counts, old_capacity, lines->capacity);
    }

    lines->lines[lines->length] = line;
    lines->counts[lines->length] = 1;
    lines->length++;
}

int Lines_get_count(Lines lines, int line) {
    for (int i = 0; i < (int)lines.length; i++) {
        if (lines.lines[i] == line) {
            return lines.counts[i];
        }
    }

    return -1;
}
