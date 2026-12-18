//
// Created by steviexx on 9/26/26.
//

#include "SGhelpers.h"
#include "../SymbolTable/SymbolTable.h"
#include "SourceGenerator.h"
#include <stdint.h>

//
static int ph_dynamic_buffer_init(DynamicBuffers *buffer, size_t capacity)
{
    buffer->data = malloc(capacity);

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

    if (extra > SIZE_MAX - buffer->length)
        return -1;

    size_t needed = buffer->length + extra;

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
    switch (control) {
        case 0:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->memoryKey.data + form->memoryKey.length, encoded, x);
            form->memoryKey.length += x;
            break;

        case 1:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->associations.data + form->associations.length, encoded, x);
            form->associations.length += x;
            break;
        case 2:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->associators.data + form->associators.length, encoded, x);
            form->associators.length += x;
            break;
        case 3:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->memoryKeyBuffer.data + form->memoryKeyBuffer.length, encoded, x);
            form->memoryKeyBuffer.length += x;
            break;
        case 4:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->associationBuffer.data + form->associationBuffer.length, encoded, x);
            form->associationBuffer.length += x;
            break;
        case 5:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->associatorBuffer.data + form->associatorBuffer.length, encoded, x);
            form->associatorBuffer.length += x;
            break;
        case 6:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->output_filename.data + form->output_filename.length, encoded, x);
            form->output_filename.length += x;
            break;
        case 7:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->input_filename.data + form->input_filename.length, encoded, x);
            form->input_filename.length += x;
            break;
        case 8:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->output_filepath.data + form->output_filepath.length, encoded, x);
            form->output_filepath.length += x;
            break;
        case 9:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->input_filepath.data + form->input_filepath.length, encoded, x);
            form->input_filename.length += x;
            break;
        case 10:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->terminal_input.data + form->terminal_input.length, encoded, x);
            form->terminal_input.length += x;
            break;
        case 11:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->encoded_memoryKey.data + form->encoded_memoryKey.length, encoded, x);
            form->encoded_memoryKey.length += x;
            break;
        case 12:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->encoded_associations.data + form->encoded_associations.length, encoded, x);
            form->encoded_associations.length += x;
            break;
        case 13:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->encoded_associators.data + form->encoded_associators.length, encoded, x);
            form->encoded_associators.length += x;
            break;
        case 14:
            if (in_ensure_capacity(&*form, x, control) != 0) {
                return -1;
            }
            memcpy(form->wC.data + form->wC.length, encoded, x);
            form->wC.length += x;
            break;
        default:
            return -1;
            break;
    } // EOS
    return 0;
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
    int associator_chk;
    char *workingChar;
    for (int i = 0; i < form->associators.length; i++)
    {
        *workingChar = form->associators.data[i];

        switch (*workingChar)
        {
            case NAMETOKEN:
                break;
            case ASSOCIATOR:
                associator_chk = 1;
                break;
            case SEMICOLON:
                break;
                // default will handle alphanumerics
            default:
                if isalnum(*workingChar) {
                    if (associator_chk != 1) {
                        i = form->associators.length;
                        break;
                    }
                    if (associator_chk == 1) {
                        if (*workingChar == COMMA) {
                            associator_chk = 0;
                        }
                        in_append_string(form, workingChar, sizeof(workingChar), 2);
                }
            }
                else
                {
                    if (*workingChar == COMMA)
                    {

                        break;
                    }
                }
                break;
        }
    }

}