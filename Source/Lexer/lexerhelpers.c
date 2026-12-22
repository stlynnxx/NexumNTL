//
// Created by steviexx on 9/24/26.
//
#include <stddef.h>
#include "lexerhelpers.h"

#include "Lexer.h"
#include "../SymbolTable/SymbolTable.h"

int lex_ensure_capacity(DynamicBuffers *buf, size_t extra) {
    if (!buf || buf->length == SIZE_MAX || extra > SIZE_MAX - buf->length - 1) return -1;
    size_t needed = buf->length + extra + 1;
    if (needed <= buf->capacity) {
        return 0;
    }
    size_t capacity = buf->capacity ? buf->capacity : 16;
    while (needed > capacity) {
        if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
    }
    char *tmp = realloc(buf->data, capacity);
    if (!tmp)
        return -1;

    buf->data = tmp;
    buf->capacity = capacity;
    return 0;
}
// append_bytes is for appending raw bytes from the given input
int lex_append_bytes(DynamicBuffers *buf, char *byte, size_t x) {
    if ((!byte && x) || lex_ensure_capacity(buf, x) != 0) {
        return -1; // failure
    }
    if (x) memcpy(buf->data + buf->length, byte, x);
    buf->length += x;
    buf->data[buf->length] = '\0';
    return 0;
}
// This is an interface for passing a string to append bytes
int lex_append_string(DynamicBuffers *buf, char *string, size_t x) {
    return lex_append_bytes(buf, string, x);
}
// This is an interface for passing chars to append_bytes
int lex_append_char(DynamicBuffers *buf, char c) {
    return (lex_append_bytes(buf, &c, 1));
}

Organizer* breakdown_init(void) {
    Organizer *brk = calloc(1, sizeof(*brk));
    if (!brk) return NULL;
    brk->memoryKey.data = calloc(32, 1);
    brk->associations.data = calloc(64, 1);
    brk->workingAssociators.data = calloc(32, 1);
    if (!brk->memoryKey.data || !brk->associations.data || !brk->workingAssociators.data) {
        breakdown_free(brk);
        return NULL;
    }
    brk->memoryKey.capacity = 32;
    brk->associations.capacity = 64;
    brk->workingAssociators.capacity = 32;
    return brk;
}
void breakdown_free(Organizer *brk) {
    if (!brk) return;
    free(brk->memoryKey.data);
    free(brk->associations.data);
    free(brk->workingAssociators.data);
    free(brk);
}

void load_init(MemoryFileLoad *load) {
    if (!load) return;
    load->mainArray = (DynamicBuffers){0};
    load->mainArray.data = calloc(32, 1);
    if (load->mainArray.data) load->mainArray.capacity = 32;
}
void load_free(MemoryFileLoad *load) {
    if (!load) return;
    free(load->mainArray.data);
    load->mainArray = (DynamicBuffers){0};
}
