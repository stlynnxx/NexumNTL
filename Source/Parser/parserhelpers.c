//
// Created by steviexx on 10/1/26.
//

#include "parserhelpers.h"
#include "Parser.h"
#include "../SourceGenerator/SourceGenerator.h"
//
int export_form_free(Export *export)
{
    if (export == NULL) {
        return -1;
    }
    free(export->memKey.data);
    free(export->association.data);
    free(export->associators.data);
    free(export->encodedMorpheme.data);
    free(export->memoryKeyScratch.data);
    free(export->associationScratch.data);
    free(export->associatorScratch.data);
    free(export);
    return 0;
}

int builder_free(Builder *builder) {
    if (builder) {
        free(builder->associatorScratch.data);
        free(builder->assocScratch.data);
        free(builder->memKeyScratch.data);
        free(builder->wC.data);
        free(builder);
        builder = NULL;
        return 0;
    }
    else {
        return -1;
    }
}

int pbuff_free(ParserBuffers *pbuffers) {
    if (pbuffers) {
        free(pbuffers->compArray.data);
        free(pbuffers->Buffers.data);
        free(pbuffers->compBuffer.data);
        free(pbuffers->writeTarget.data);
        free(pbuffers->in_filename.data);
        free(pbuffers->out_filename.data);
        free(pbuffers->line.data);
        free(pbuffers);
        pbuffers = NULL;
        return 0;
    }
    else {
        return -1;
    }
}

int export_form_ensure_capacity(Export *export, size_t extra, int control)
{
    if (!export) return -1;
    size_t needed;
    size_t capacity;

    switch (control) {
        case 0: {
            if (export->memKey.length == SIZE_MAX || extra > SIZE_MAX - export->memKey.length - 1) return -1;
            needed = export->memKey.length + extra + 1;
            if (needed <= export->memKey.capacity) {
                return 0;
            }
            capacity = export->memKey.capacity ? export->memKey.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(export->memKey.data, capacity);
            if (!tmp) {
                return -1;
            }
            export->memKey.data = tmp;
            export->memKey.capacity = capacity;
            return 0;
        }
        case 1: {
            if (export->association.length == SIZE_MAX || extra > SIZE_MAX - export->association.length - 1) return -1;
            needed = export->association.length + extra + 1;
            if (needed <= export->association.capacity) {
                return 0;
            }
            capacity = export->association.capacity ? export->association.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(export->association.data, capacity);
            if (!tmp) {
                return -1;
            }
            export->association.data = tmp;
            export->association.capacity = capacity;
            return 0;
            break;
        }
        case 2: {
            if (export->associators.length == SIZE_MAX || extra > SIZE_MAX - export->associators.length - 1) return -1;
            needed = export->associators.length + extra + 1;
            if (needed <= export->associators.capacity) {
                return 0;
            }
            capacity = export->associators.capacity ? export->associators.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(export->associators.data, capacity);
            if (!tmp) {
                return -1;
            }
            export->associators.data = tmp;
            export->associators.capacity = capacity;
            return 0;

            break;
        }
        case 3: {
            if (export->encodedMorpheme.length == SIZE_MAX || extra > SIZE_MAX - export->encodedMorpheme.length - 1) return -1;
            needed = export->encodedMorpheme.length + extra + 1;
            if (needed <= export->encodedMorpheme.capacity) {
                return 0;
            }
            capacity = export->encodedMorpheme.capacity ? export->encodedMorpheme.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(export->encodedMorpheme.data, capacity);
            if (!tmp) {
                return -1;
            }
            export->encodedMorpheme.data = tmp;
            export->encodedMorpheme.capacity = capacity;
            return 0;
            break;
        }
        case 4: {
            if (export->memoryKeyScratch.length == SIZE_MAX || extra > SIZE_MAX - export->memoryKeyScratch.length - 1) return -1;
            needed = export->memoryKeyScratch.length + extra + 1;
            if (needed <= export->memoryKeyScratch.capacity) {
                return 0;
            }
            capacity = export->memoryKeyScratch.capacity ? export->memoryKeyScratch.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(export->memoryKeyScratch.data, capacity);
            if (!tmp) {
                return -1;
            }
            export->memoryKeyScratch.data = tmp;
            export->memoryKeyScratch.capacity = capacity;
            return 0;
            break;
        }
        case 5: {
            if (export->associationScratch.length == SIZE_MAX || extra > SIZE_MAX - export->associationScratch.length - 1) return -1;
            needed = export->associationScratch.length + extra + 1;
            if (needed <= export->associationScratch.capacity) {
                return 0;
            }
            capacity = export->associationScratch.capacity ? export->associationScratch.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(export->associationScratch.data, capacity);
            if (!tmp) {
                return -1;
            }
            export->associationScratch.data = tmp;
            export->associationScratch.capacity = capacity;
            return 0;
            break;
        }
        case 6: {
            if (export->associatorScratch.length == SIZE_MAX || extra > SIZE_MAX - export->associatorScratch.length - 1) return -1;
            needed = export->associatorScratch.length + extra + 1;
            if (needed <= export->associatorScratch.capacity) {
                return 0;
            }
            capacity = export->associatorScratch.capacity ? export->associatorScratch.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(export->associatorScratch.data, capacity);
            if (!tmp) {
                return -1;
            }
            export->associatorScratch.data = tmp;
            export->associatorScratch.capacity = capacity;
            return 0;
            break;
        }
        default:
            return -1;
            break;
    }
}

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


//
Export* export_form_init(void)
{
    Export *ex = calloc(1, sizeof(Export));

    if (ex == NULL)
        return NULL;

    if (
        ph_dynamic_buffer_init(&ex->association, 32) ||
        ph_dynamic_buffer_init(&ex->memKey, 32) ||
        ph_dynamic_buffer_init(&ex->encodedMorpheme, 32) ||
        ph_dynamic_buffer_init(&ex->associators, 32) ||
        ph_dynamic_buffer_init(&ex->associatorScratch, 32) ||
        ph_dynamic_buffer_init(&ex->memoryKeyScratch, 32) ||
        ph_dynamic_buffer_init(&ex->associationScratch, 32)
    )
    {
        export_form_free(ex);
        return NULL;
    }

    return ex;
}

Builder* build_init(void) {
    Builder *builderr = calloc(1, sizeof(*builderr));
    if (!builderr) return NULL;
    if (ph_dynamic_buffer_init(&builderr->memKeyScratch, 32) ||
        ph_dynamic_buffer_init(&builderr->assocScratch, 32) ||
        ph_dynamic_buffer_init(&builderr->associatorScratch, 32) ||
        ph_dynamic_buffer_init(&builderr->wC, 32)) {
        builder_free(builderr);
        return NULL;
    }
    return builderr;
}

ParserBuffers* pbuffers_init(void) {
    ParserBuffers *pbuffers = calloc(1, sizeof(*pbuffers));
    if (!pbuffers) return NULL;
    if (ph_dynamic_buffer_init(&pbuffers->compArray, 32) ||
        ph_dynamic_buffer_init(&pbuffers->compBuffer, 32) ||
        ph_dynamic_buffer_init(&pbuffers->Buffers, 32) ||
        ph_dynamic_buffer_init(&pbuffers->line, 32) ||
        ph_dynamic_buffer_init(&pbuffers->writeTarget, 32) ||
        ph_dynamic_buffer_init(&pbuffers->in_filename, 32) ||
        ph_dynamic_buffer_init(&pbuffers->out_filename, 32)) {
        pbuff_free(pbuffers);
        return NULL;
    }
    return pbuffers;
}


//
// append_bytes is for appending raw bytes from the given input
int infile_to_nexc_exp_append_bytes(Export *export, unsigned char *byte, size_t x, int control)
{
    if (!export || (!byte && x)) return -1;
    DynamicBuffers *buffer;
    switch (control) {
        case 0: buffer = &export->memKey; break;
        case 1: buffer = &export->association; break;
        case 2: buffer = &export->associators; break;
        case 3: buffer = &export->encodedMorpheme; break;
        case 4: buffer = &export->memoryKeyScratch; break;
        case 5: buffer = &export->associationScratch; break;
        case 6: buffer = &export->associatorScratch; break;
        default: return -1;
    }
    if (export_form_ensure_capacity(export, x, control) != 0) return -1;
    if (x) memcpy(buffer->data + buffer->length, byte, x);
    buffer->length += x;
    buffer->data[buffer->length] = '\0';
    return 0;
}

// This is an interface for passing a string to append bytes
int infile_to_nexc_exp_append_string(Export *export,unsigned char *string, size_t x, int control) {
    return infile_to_nexc_exp_append_bytes(export, string, x, control);
}



// for builder
int builder_ensure_capacity(Builder *builderr, size_t extra, int control)
{
    if (!builderr) return -1;
    size_t needed;
    size_t capacity;

    switch (control) {
        case 0: {
            if (builderr->memKeyScratch.length == SIZE_MAX || extra > SIZE_MAX - builderr->memKeyScratch.length - 1) return -1;
            needed = builderr->memKeyScratch.length + extra + 1;
            if (needed <= builderr->memKeyScratch.capacity) {
                return 0;
            }
            capacity = builderr->memKeyScratch.capacity ? builderr->memKeyScratch.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(builderr->memKeyScratch.data, capacity);
            if (!tmp) {
                return -1;
            }
            builderr->memKeyScratch.data = tmp;
            builderr->memKeyScratch.capacity = capacity;
            return 0;
        }
        case 1: {
            if (builderr->assocScratch.length == SIZE_MAX || extra > SIZE_MAX - builderr->assocScratch.length - 1) return -1;
            needed = builderr->assocScratch.length + extra + 1;
            if (needed <= builderr->assocScratch.capacity) {
                return 0;
            }
            capacity = builderr->assocScratch.capacity ? builderr->assocScratch.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(builderr->assocScratch.data, capacity);
            if (!tmp) {
                return -1;
            }
            builderr->assocScratch.data = tmp;
            builderr->assocScratch.capacity = capacity;
            return 0;
            break;
        }
        case 2: {
            if (builderr->associatorScratch.length == SIZE_MAX || extra > SIZE_MAX - builderr->associatorScratch.length - 1) return -1;
            needed = builderr->associatorScratch.length + extra + 1;
            if (needed <= builderr->associatorScratch.capacity) {
                return 0;
            }
            capacity = builderr->associatorScratch.capacity ? builderr->associatorScratch.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(builderr->associatorScratch.data, capacity);
            if (!tmp) {
                return -1;
            }
            builderr->associatorScratch.data = tmp;
            builderr->associatorScratch.capacity = capacity;
            return 0;

            break;
        }
        case 3: {
            if (builderr->wC.length == SIZE_MAX || extra > SIZE_MAX - builderr->wC.length - 1) return -1;
            needed = builderr->wC.length + extra + 1;
            if (needed <= builderr->wC.capacity) {
                return 0;
            }
            capacity = builderr->wC.capacity ? builderr->wC.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(builderr->wC.data, capacity);
            if (!tmp) {
                return -1;
            }
            builderr->wC.data = tmp;
            builderr->wC.capacity = capacity;
            return 0;
            break;
        }
        default:
            return -1;
            break;
    }
}

// builder appending
int builder_append_bytes(Builder *builderr, char *byte, size_t x, int control)
{
    if (!builderr || (!byte && x)) return -1;
    DynamicBuffers *buffer;
    switch (control) {
        case 0: buffer = &builderr->memKeyScratch; break;
        case 1: buffer = &builderr->assocScratch; break;
        case 2: buffer = &builderr->associatorScratch; break;
        case 3: buffer = &builderr->wC; break;
        default: return -1;
    }
    if (builder_ensure_capacity(builderr, x, control) != 0) return -1;
    if (x) memcpy(buffer->data + buffer->length, byte, x);
    buffer->length += x;
    buffer->data[buffer->length] = '\0';
    return 0;
}

// This is an interface for passing a string to append bytes
int builder_append_string(Builder *builderr, char *string, size_t x, int control) {
    return builder_append_bytes(builderr, string, x, control);
}
// This is an interface for passing chars to append_bytes
int builder_append_char(Builder *builderr, char c, int control) {
    return (builder_append_bytes(builderr, &c,1, control));
}

// pbuffers appending
int pbuff_ensure_capacity(ParserBuffers *pbuffer, size_t extra, int control)
{
    if (!pbuffer) return -1;
    size_t needed;
    size_t capacity;

    switch (control) {
        case 0: {
            if (pbuffer->compArray.length == SIZE_MAX || extra > SIZE_MAX - pbuffer->compArray.length - 1) return -1;
            needed = pbuffer->compArray.length + extra + 1;
            if (needed <= pbuffer->compArray.capacity) {
                return 0;
            }
            capacity = pbuffer->compArray.capacity ? pbuffer->compArray.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(pbuffer->compArray.data, capacity);
            if (!tmp) {
                return -1;
            }
            pbuffer->compArray.data = tmp;
            pbuffer->compArray.capacity = capacity;
            return 0;
        }
        case 1: {
            if (pbuffer->compBuffer.length == SIZE_MAX || extra > SIZE_MAX - pbuffer->compBuffer.length - 1) return -1;
            needed = pbuffer->compBuffer.length + extra + 1;
            if (needed <= pbuffer->compBuffer.capacity) {
                return 0;
            }
            capacity = pbuffer->compBuffer.capacity ? pbuffer->compBuffer.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(pbuffer->compBuffer.data, capacity);
            if (!tmp) {
                return -1;
            }
            pbuffer->compBuffer.data = tmp;
            pbuffer->compBuffer.capacity = capacity;
            return 0;
            break;
        }
        case 2: {
            if (pbuffer->Buffers.length == SIZE_MAX || extra > SIZE_MAX - pbuffer->Buffers.length - 1) return -1;
            needed = pbuffer->Buffers.length + extra + 1;
            if (needed <= pbuffer->Buffers.capacity) {
                return 0;
            }
            capacity = pbuffer->Buffers.capacity ? pbuffer->Buffers.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(pbuffer->Buffers.data, capacity);
            if (!tmp) {
                return -1;
            }
            pbuffer->Buffers.data = tmp;
            pbuffer->Buffers.capacity = capacity;
            return 0;

            break;
        }
        case 3: {
            if (pbuffer->line.length == SIZE_MAX || extra > SIZE_MAX - pbuffer->line.length - 1) return -1;
            needed = pbuffer->line.length + extra + 1;
            if (needed <= pbuffer->line.capacity) {
                return 0;
            }
            capacity = pbuffer->line.capacity ? pbuffer->line.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(pbuffer->line.data, capacity);
            if (!tmp) {
                return -1;
            }
            pbuffer->line.data = tmp;
            pbuffer->line.capacity = capacity;
            return 0;
            break;
        }
        case 4: {
            if (pbuffer->writeTarget.length == SIZE_MAX || extra > SIZE_MAX - pbuffer->writeTarget.length - 1) return -1;
            needed = pbuffer->writeTarget.length + extra + 1;
            if (needed <= pbuffer->writeTarget.capacity) {
                return 0;
            }
            capacity = pbuffer->writeTarget.capacity ? pbuffer->writeTarget.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(pbuffer->writeTarget.data, capacity);
            if (!tmp) {
                return -1;
            }
            pbuffer->writeTarget.data = tmp;
            pbuffer->writeTarget.capacity = capacity;
            return 0;

            break;
        }
        case 5: {
            if (pbuffer->in_filename.length == SIZE_MAX || extra > SIZE_MAX - pbuffer->in_filename.length - 1) return -1;
            needed = pbuffer->in_filename.length + extra + 1;
            if (needed <= pbuffer->in_filename.capacity) {
                return 0;
            }
            capacity = pbuffer->in_filename.capacity ? pbuffer->in_filename.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(pbuffer->in_filename.data, capacity);
            if (!tmp) {
                return -1;
            }
            pbuffer->in_filename.data = tmp;
            pbuffer->in_filename.capacity = capacity;
            return 0;

            break;
        }
        case 6: {
            if (pbuffer->out_filename.length == SIZE_MAX || extra > SIZE_MAX - pbuffer->out_filename.length - 1) return -1;
            needed = pbuffer->out_filename.length + extra + 1;
            if (needed <= pbuffer->out_filename.capacity) {
                return 0;
            }
            capacity = pbuffer->out_filename.capacity ? pbuffer->out_filename.capacity : 16;
            while (needed > capacity) {
                if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
            }
            char *tmp = realloc(pbuffer->out_filename.data, capacity);
            if (!tmp) {
                return -1;
            }
            pbuffer->out_filename.data = tmp;
            pbuffer->out_filename.capacity = capacity;
            return 0;
            break;
        }
        default:
            return -1;
            break;
    }
}

//
int pbuff_append_bytes(ParserBuffers *pbuffers, char *byte, size_t x, int control)
{
    if (!pbuffers || (!byte && x)) return -1;
    DynamicBuffers *buffer;
    switch (control) {
        case 0: buffer = &pbuffers->compArray; break;
        case 1: buffer = &pbuffers->compBuffer; break;
        case 2: buffer = &pbuffers->Buffers; break;
        case 3: buffer = &pbuffers->line; break;
        case 4: buffer = &pbuffers->writeTarget; break;
        case 5: buffer = &pbuffers->in_filename; break;
        case 6: buffer = &pbuffers->out_filename; break;
        default: return -1;
    }
    if (pbuff_ensure_capacity(pbuffers, x, control) != 0) return -1;
    if (x) memcpy(buffer->data + buffer->length, byte, x);
    buffer->length += x;
    buffer->data[buffer->length] = '\0';
    return 0;
}

//
// This is an interface for passing a string to append bytes
int  pbuff_append_string(ParserBuffers *pbuffers, char *string, size_t x, int control) {
    return pbuff_append_bytes(pbuffers, string, x, control);
}
// This is an interface for passing chars to append_bytes
int pbuff_append_char(ParserBuffers *pbuffers, char c, int control) {
    return (pbuff_append_bytes(pbuffers, &c,1, control));
}
