#include "lib.h"
#include "chunk.h"
#include "debug.h"

void run(void) {
    Chunk chunk = Chunk_new();

    for (int i = 0; i < 10; i++) {
        Chunk_write(&chunk, OP_RETURN, i);
    }

    int constant = Chunk_add_constant(&chunk, 1.2);
    Chunk_write(&chunk, OP_CONSTANT, 123);
    Chunk_write(&chunk, constant, 123);

    Chunk_write(&chunk, OP_RETURN, 123);

    int constant2 = Chunk_add_constant(&chunk, 3.14);
    Chunk_write(&chunk, OP_CONSTANT, 254);
    Chunk_write(&chunk, constant2, 254);

    Chunk_write(&chunk, OP_RETURN, 254);
    Chunk_write(&chunk, OP_RETURN, 254);
    Chunk_write(&chunk, OP_RETURN, 254);

    Chunk_write(&chunk, OP_RETURN, 255);

    disassemble_chunk(&chunk, "test chunk");

    Chunk_delete(&chunk);
}
