//
// Created by steviexx on 9/24/26.
//

#include "usrmorhelpers.h"

//
Unencoded* unencoded_init(void)
{
    Unencoded *unencoded = calloc(1, sizeof(Unencoded));

    if (unencoded == NULL)
        return NULL;

    unencoded->morpheme.data = calloc(16, 1);
    unencoded->memoryKey.data = calloc(16, 1);
    unencoded->association.data = calloc(16, 1);
    unencoded->associator.data = calloc(16, 1);

    if (unencoded->morpheme.data == NULL ||
        unencoded->memoryKey.data == NULL ||
        unencoded->association.data == NULL ||
        unencoded->associator.data == NULL) {

        free(unencoded->morpheme.data);
        free(unencoded->memoryKey.data);
        free(unencoded->association.data);
        free(unencoded->associator.data);
        free(unencoded);
        return NULL;
        }

    unencoded->morpheme.capacity = 16;
    unencoded->memoryKey.capacity = 16;
    unencoded->association.capacity = 16;
    unencoded->associator.capacity = 16;

    return unencoded;
}

int unencoded_free(Unencoded* unencoded) {
    if (!unencoded) return -1;
    free(unencoded->morpheme.data);
    free(unencoded->memoryKey.data);
    free(unencoded->association.data);
    free(unencoded->associator.data);
    free(unencoded);
    unencoded = NULL;
    return 0;
}


int usr_ensure_capacity(Unencoded *unencoded, size_t extra) {
    if (!unencoded || unencoded->morpheme.length == SIZE_MAX || extra > SIZE_MAX - unencoded->morpheme.length - 1) return -1;
    size_t needed = unencoded->morpheme.length + extra + 1;
    if (needed <= unencoded->morpheme.capacity) {
        return 0;
    }
    size_t capacity = unencoded->morpheme.capacity ? unencoded->morpheme.capacity : 16;
    while (needed > capacity) {
        if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
    }
    char *tmp = realloc(unencoded->morpheme.data, capacity);
    if (!tmp)
        return -1;

    unencoded->morpheme.data = tmp;
    unencoded->morpheme.capacity = capacity;
    return 0;
}

//
// append_bytes is for appending raw bytes from the given input
int usr_append_bytes(Unencoded *unencoded, const void *form, size_t x) {
    if ((!form && x) || usr_ensure_capacity(unencoded, x) != 0) {
        return -1; // failure
    }
    if (x) memcpy(unencoded->morpheme.data + unencoded->morpheme.length, form, x);
    unencoded->morpheme.length += x;
    unencoded->morpheme.data[unencoded->morpheme.length] = '\0';
    return 0;
}
//
// This is an interface for passing a string to append bytes
int terminalToNexcUsrAppendString(Unencoded *unencoded, InputForm *form) {
    return form ? usr_append_bytes(unencoded, form->wC.data, form->wC.length) : -1;
}

int usr_append_string(Unencoded *unencoded, char *byte, int foundI, size_t x) {
    (void)foundI;
    return byte ? usr_append_bytes(unencoded, byte, x) : -1;
}
// This is an interface for passing chars to append_bytes
int usr_append_char(Unencoded *unencoded, char c) {
    return (usr_append_bytes(unencoded, &c, 1));
}