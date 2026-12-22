//
// Created by steviexx on 9/26/26.
//

#include "SGhelpers.h"
#include "../SymbolTable/SymbolTable.h"
#include "SourceGenerator.h"
#include <stdint.h>
#include <ctype.h>

//
static int ph_dynamic_buffer_init(DynamicBuffers *buffer, size_t capacity)
{
    buffer->data = calloc(capacity, 1);

    if (buffer->data == NULL)
        return -1;

    buffer->length = 0;
    buffer->capacity = capacity;

    return 0;
}

InputForm* input_init(void)
{
    InputForm *form = calloc(1, sizeof(InputForm));

    if (form == NULL)
        return NULL;

    if (
        ph_dynamic_buffer_init(&form->associators, 32) ||
        ph_dynamic_buffer_init(&form->associations, 32) ||
        ph_dynamic_buffer_init(&form->memoryKey, 32) ||
        ph_dynamic_buffer_init(&form->memoryKeyBuffer, 32) ||
        ph_dynamic_buffer_init(&form->associationBuffer, 32) ||
        ph_dynamic_buffer_init(&form->associatorBuffer, 32) ||
        ph_dynamic_buffer_init(&form->output_filename, 16) ||
        ph_dynamic_buffer_init(&form->input_filename, 16) ||
        ph_dynamic_buffer_init(&form->input_filepath, 16) ||
        ph_dynamic_buffer_init(&form->output_filepath, 16) ||
        ph_dynamic_buffer_init(&form->terminal_input, 16) ||
        ph_dynamic_buffer_init(&form->encoded_memoryKey, 16) ||
        ph_dynamic_buffer_init(&form->encoded_associations, 16) ||
        ph_dynamic_buffer_init(&form->encoded_associators, 16) ||
        ph_dynamic_buffer_init(&form->wC, 16)
    )
    {
        input_free(form);
        return NULL;
    }

    return form;
}

//
int input_free(InputForm *form)
{
    if (form == NULL)
        return -1;

    free(form->associators.data);
    free(form->associations.data);
    free(form->memoryKey.data);
    free(form->output_filename.data);
    free(form->input_filename.data);
    free(form->memoryKeyBuffer.data);
    free(form->associationBuffer.data);
    free(form->associatorBuffer.data);
    free(form->output_filepath.data);
    free(form->input_filepath.data);
    free(form->terminal_input.data);
    free(form->encoded_memoryKey.data);
    free(form->encoded_associations.data);
    free(form->encoded_associators.data);
    free(form->wC.data);

    free(form);

    return 0;
}

//
int in_ensure_capacity(InputForm *form, size_t extra, int control)
{
    if (form == NULL)
        return -1;

    DynamicBuffers *buffer = NULL;

    switch (control) {
        case 0:  buffer = &form->memoryKey; break;
        case 1:  buffer = &form->associations; break;
        case 2:  buffer = &form->associators; break;
        case 3:  buffer = &form->memoryKeyBuffer; break;
        case 4:  buffer = &form->associationBuffer; break;
        case 5:  buffer = &form->associatorBuffer; break;
        case 6:  buffer = &form->output_filename; break;
        case 7:  buffer = &form->input_filename; break;
        case 8:  buffer = &form->output_filepath; break;
        case 9:  buffer = &form->input_filepath; break;
        case 10: buffer = &form->terminal_input; break;
        case 11: buffer = &form->encoded_memoryKey; break;
        case 12: buffer = &form->encoded_associations; break;
        case 13: buffer = &form->encoded_associators; break;
        case 14: buffer = &form->wC; break;

        default:
            return -1;
    }

    if (buffer->length == SIZE_MAX || extra > SIZE_MAX - buffer->length - 1)
        return -1;

    size_t needed = buffer->length + extra + 1;

    if (needed <= buffer->capacity)
        return 0;

    size_t capacity = buffer->capacity ? buffer->capacity : 16;

    while (capacity < needed) {
        if (capacity > SIZE_MAX / 2)
            return -1;

        capacity *= 2;
    }

    char *tmp = realloc(buffer->data, capacity);

    if (tmp == NULL)
        return -1;

    buffer->data = tmp;
    buffer->capacity = capacity;

    return 0;
}

// append_bytes is for appending raw bytes from the given input

int unsigned_char_in_append_bytes(InputForm *form, unsigned char *encoded, size_t x, int control) {
    return in_append_bytes(form, (const char *)encoded, x, control);
}

//
int in_append_bytes(InputForm *form, const char *byte,
                    size_t x, int control)
{
    if (form == NULL || (byte == NULL && x > 0))
        return -1;

    DynamicBuffers *buffer = NULL;

    switch (control) {
        case 0:  buffer = &form->memoryKey; break;
        case 1:  buffer = &form->associations; break;
        case 2:  buffer = &form->associators; break;
        case 3:  buffer = &form->memoryKeyBuffer; break;
        case 4:  buffer = &form->associationBuffer; break;
        case 5:  buffer = &form->associatorBuffer; break;
        case 6:  buffer = &form->output_filename; break;
        case 7:  buffer = &form->input_filename; break;
        case 8:  buffer = &form->output_filepath; break;
        case 9:  buffer = &form->input_filepath; break;
        case 10: buffer = &form->terminal_input; break;
        case 11: buffer = &form->encoded_memoryKey; break;
        case 12: buffer = &form->encoded_associations; break;
        case 13: buffer = &form->encoded_associators; break;
        case 14: buffer = &form->wC; break;

        default:
            return -1;
    }

    if (in_ensure_capacity(form, x, control) != 0)
        return -1;

    if (x > 0) {
        memcpy(buffer->data + buffer->length, byte, x);
        buffer->length += x;
    }
    buffer->data[buffer->length] = '\0';

    return 0;
}

int unsigned_char_in_append_string(InputForm  *form, unsigned char *encodedString, size_t x, int control) {
    return (unsigned_char_in_append_bytes(form, encodedString, x, control));
}

//
// This is an interface for passing a string to append bytes
int in_append_string(InputForm *form, const char *string, size_t x, int control)
{
    return in_append_bytes(form, string, x, control);
}

// This is an interface for passing chars to append_bytes
int in_append_char(InputForm *form, char c, int control) {
    return (in_append_bytes(form, &c, 1, control));
}
void SG_line_parse(InputForm *form) {
    if (!form) return;
    int associator_chk = 0;
    form->associatorBuffer.length = 0;
    for (size_t i = 0; i < form->associators.length; i++) {
        char workingChar = form->associators.data[i];
        if (workingChar == ASSOCIATOR) associator_chk = 1;
        else if (workingChar == COMMA || workingChar == SEMICOLON) associator_chk = 0;
        else if (associator_chk && isalnum((unsigned char)workingChar)) {
            if (in_append_char(form, workingChar, associatorBuffer)) return;
        }
    }
}