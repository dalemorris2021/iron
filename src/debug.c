#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "debug.h"
#include "value.h"

typedef struct {
    int line;
    bool is_first;
} IsFirstReturn;

static int simple_instruction(const char *name, size_t offset) {
    printf("%s\n", name);

    return offset + 1;
}

static int constant_instruction(const char *name, Chunk *chunk, int offset) {
    uint8_t constant = chunk->code[offset + 1];
    printf("%-16s %4d '", name, (int)constant);
    Value_print(chunk->constants.values[constant]);
    printf("'\n");
    return offset + 2;
}

// sets `line` to line number of instruction
static IsFirstReturn is_first_instruction_of_line(Chunk *chunk, size_t offset) {
    int current_line = 0;
    bool is_first;

    size_t i = 0;
    while (true) {
        size_t current_line_count = chunk->lines.counts[current_line];
        if (offset == i) { // offset is the first instruction of the current line
            is_first = true;
            break;
        } else if (offset < i + current_line_count) { // offset is later in the current line
            is_first = false;
            break;
        } else { // offset is in a later line
            i += current_line_count;
            current_line++;
        }
    }

    return (IsFirstReturn){
        .line = current_line,
        .is_first = is_first,
    };
}

void disassemble_chunk(Chunk *chunk, const char *name) {
    printf("== %s ==\n", name);

    for (size_t offset = 0; offset < chunk->length;) {
        offset = disassemble_instruction(chunk, offset);
    }
}

size_t disassemble_instruction(Chunk *chunk, size_t offset) {
    // print offset
    printf("%04d ", (int)offset);

    // print current line number or `|` if it's the same as the previous line number
    IsFirstReturn is_first_return = is_first_instruction_of_line(chunk, offset);
    int current_line = is_first_return.line;
    bool is_first = is_first_return.is_first;
    if (is_first) {
        printf("%4d ", chunk->lines.lines[current_line]);
    } else {
        printf(" | ");
    }

    // print the instruction at the offset and return the offset of the next instruction
    uint8_t instruction = chunk->code[offset];
    switch (instruction) {
    case OP_CONSTANT:
        return constant_instruction("OP_CONSTANT", chunk, offset);
    case OP_RETURN:
        return simple_instruction("OP_RETURN", offset);
    default:
        printf("unknown opcode %d\n", (int)offset);
        return offset + 1;
    }
}
