#include <stdint.h>

#include "chunk.h"
#include "memory.h"

Chunk Chunk_new(void) {
    return (Chunk){
        .length = 0,
        .capacity = 0,
        .code = NULL,
        .lines = Lines_new(),
        .constants = ValueArray_new(),
    };
}

void Chunk_delete(Chunk *chunk) {
    FREE_ARRAY(uint8_t, chunk->code, chunk->capacity);
    chunk->code = NULL;
    Lines_delete(&chunk->lines);
    ValueArray_delete(&chunk->constants);
}

void Chunk_write(Chunk *chunk, uint8_t byte, int line) {
    if (chunk->capacity <= chunk->length) {
        size_t old_capacity = chunk->capacity;
        chunk->capacity = GROW_CAPACITY(old_capacity);
        chunk->code = GROW_ARRAY(uint8_t, chunk->code, old_capacity, chunk->capacity);
    }

    chunk->code[chunk->length] = byte;
    Lines_write(&chunk->lines, line);
    chunk->length++;
}

size_t Chunk_add_constant(Chunk *chunk, Value value) {
    ValueArray_write(&chunk->constants, value);
    return chunk->constants.length - 1;
}
