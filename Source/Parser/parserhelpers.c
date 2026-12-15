//
// Created by steviexx on 10/1/26.
//

#include "parserhelpers.h"
#include "Parser.h"
#include "../SourceGenerator/SourceGenerator.h"

int export_form_free(Export *export) {
    if (export) {
        free(export->memKey.data);
        free(export->association.data);
        free(export->associators.data);
        free(export->encodedMorpheme.data);
        free(export->memoryKeyScratch.data);
        free(export->associationScratch.data);
        free(export->associatorScratch.data);
        free(export);
        export = NULL;
        return 0;
    }
    else {
        return -1;
    }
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
    size_t needed;
    size_t capacity;

    switch (control) {
        case 0: {
            needed = export->memKey.length + extra;
            if (needed <= export->memKey.capacity) {
                return 0;
            }
            capacity = export->memKey.capacity ? export->memKey.capacity : 16;
            while (needed > capacity) {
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
            needed = export->association.length + extra;
            if (needed <= export->association.capacity) {
                return 0;
            }
            capacity = export->association.capacity ? export->association.capacity : 16;
            while (needed > capacity) {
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
            needed = export->associators.length + extra;
            if (needed <= export->associators.capacity) {
                return 0;
            }
            capacity = export->associators.capacity ? export->associators.capacity : 16;
            while (needed > capacity) {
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
            needed = export->encodedMorpheme.length + extra;
            if (needed <= export->encodedMorpheme.capacity) {
                return 0;
            }
            capacity = export->encodedMorpheme.capacity ? export->encodedMorpheme.capacity : 16;
            while (needed > capacity) {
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
            needed = export->memoryKeyScratch.length + extra;
            if (needed <= export->memoryKeyScratch.capacity) {
                return 0;
            }
            capacity = export->memoryKeyScratch.capacity ? export->memoryKeyScratch.capacity : 16;
            while (needed > capacity) {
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
            needed = export->associationScratch.length + extra;
            if (needed <= export->associationScratch.capacity) {
                return 0;
            }
            capacity = export->associationScratch.capacity ? export->associationScratch.capacity : 16;
            while (needed > capacity) {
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
            needed = export->associatorScratch.length + extra;
            if (needed <= export->associatorScratch.capacity) {
                return 0;
            }
            capacity = export->associatorScratch.capacity ? export->associatorScratch.capacity : 16;
            while (needed > capacity) {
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
Export* export_form_init()
{
    Export *ex = malloc(sizeof(Export));

    ex->association.length = 0;
    ex->association.capacity = 0;

    ex->memKey.length = 0;
    ex->memKey.capacity = 0;

    ex->encodedMorpheme.length = 0;
    ex->encodedMorpheme.capacity = 0;

    ex->associators.length = 0;
    ex->associators.capacity = 0;

    ex->associatorScratch.length = 0;
    ex->associatorScratch.capacity = 0;

    ex->memoryKeyScratch.length = 0;
    ex->memoryKeyScratch.capacity = 0;

    ex->associationScratch.length = 0;
    ex->associationScratch.capacity = 0;


    ex->encodedMorpheme.data = malloc(32);
    ex->memKey.data = malloc(32);
    ex->association.data = malloc(32);
    ex->associators.data = malloc(32);
    ex->memoryKeyScratch.data = malloc(32);
    ex->associationScratch.data = malloc(32);
    ex->associatorScratch.data = malloc(32);

    if (!ex->memKey.data || !ex->association.data || !ex->associators.data || !ex->associatorScratch.data || !ex->memoryKeyScratch.data || !ex->associationScratch.data) {
        perror("exp_init malloc failed");
        exit(EXIT_FAILURE);
    }
    return ex;
}

Builder* build_init() {
    Builder *builderr = malloc(sizeof(Builder));
    builderr->associatorScratch.length = 0;
    builderr->associatorScratch.capacity = 0;\
    builderr->assocScratch.length = 0;
    builderr->assocScratch.capacity = 0;
    builderr->memKeyScratch.length = 0;
    builderr->memKeyScratch.capacity = 0;
    builderr->wC.length = 0;
    builderr->wC.capacity = 0;
    builderr->memKeyScratch.data = malloc(32);
    builderr->assocScratch.data = malloc(64);
    builderr->associatorScratch.data = malloc(32);
    builderr->wC.data = malloc(2);
    if (!builderr->memKeyScratch.data || !builderr->assocScratch.data || !builderr->associatorScratch.data || !builderr->wC.data || !builderr->assocScratch.data)
    {
        perror("build_init malloc failed");
        exit(EXIT_FAILURE);
    }
    return builderr;
}

ParserBuffers* pbuffers_init() {
    ParserBuffers *pbuffers = malloc(sizeof(ParserBuffers));
    pbuffers->compBuffer.length = 0;
    pbuffers->compBuffer.capacity = 0;

    pbuffers->compArray.length = 0;
    pbuffers->compArray.capacity = 0;

    pbuffers->Buffers.length = 0;
    pbuffers->Buffers.capacity = 0;

    pbuffers->line.length = 0;
    pbuffers->line.capacity = 0;

    pbuffers->writeTarget.length = 0;
    pbuffers->writeTarget.capacity = 0;

    pbuffers->in_filename.length = 0;
    pbuffers->in_filename.capacity = 0;

    pbuffers->out_filename.length = 0;
    pbuffers->out_filename.capacity = 0;



    pbuffers->line.data = malloc(16);
    pbuffers->Buffers.data = malloc(32);
    pbuffers->compArray.data = malloc(32);
    pbuffers->compBuffer.data = malloc(32);
    pbuffers->writeTarget.data = malloc(8);
    pbuffers->in_filename.data = malloc(8);
    pbuffers->out_filename.data = malloc(8);

    if (!pbuffers->Buffers.data || !pbuffers->compArray.data || !pbuffers->compBuffer.data || !pbuffers->line.data) {
        perror("pbuffers_init malloc failed");
        exit(EXIT_FAILURE);
    }
    return pbuffers;
}


//
// append_bytes is for appending raw bytes from the given input
int infile_to_nexc_exp_append_bytes(Export *export, unsigned char *byte, size_t x, int control)
{

    if (export_form_ensure_capacity(export, x, control) != 0) {
        return -1; // failure
    }
    switch (control) {
        case 0:
            memcpy(export->memKey.data + export->memKey.length, byte, x);
            export->memKey.length += x;
            return 0;
            break;
        case 1:
            memcpy(export->associators.data + export->associators.length, byte, x);
            export->associators.length += x;
            return 0;
            break;
        case 2:
            memcpy(export->association.data + export->association.length, byte, x);
            export->association.length += x;
            return 0;
            break;
        case 3:
            memcpy(export->encodedMorpheme.data + export->encodedMorpheme.length, byte, x);
            export->encodedMorpheme.length += x;
            return 0;
            break;
        case 4:
            memcpy(export->memoryKeyScratch.data + export->memoryKeyScratch.length, byte, x);
            export->memoryKeyScratch.length += x;
            return 0;
            break;
        case 5:
            memcpy(export->associationScratch.data + export->associationScratch.length, byte, x);
            export->associationScratch.length += x;
            return 0;
        case 6:
            memcpy(export->associatorScratch.data + export->associatorScratch.length, byte, x);
            export->associatorScratch.length += x;
            return 0;
        default:
            perror("Default error");
            exit(EXIT_FAILURE);
            break;
    }
    return 0;
}

// This is an interface for passing a string to append bytes
int infile_to_nexc_exp_append_string(Export *export,unsigned char *string, size_t x, int control) {
    return (infile_to_nexc_exp_append_bytes(export,string, strlen(string), control));
}



// for builder
int builder_ensure_capacity(Builder *builderr, size_t extra, int control)
{
    size_t needed;
    size_t capacity;

    switch (control) {
        case 0: {
            needed = builderr->memKeyScratch.length + extra;
            if (needed <= builderr->memKeyScratch.capacity) {
                return 0;
            }
            capacity = builderr->memKeyScratch.capacity ? builderr->memKeyScratch.capacity : 16;
            while (needed > capacity) {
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
            needed = builderr->assocScratch.length + extra;
            if (needed <= builderr->assocScratch.capacity) {
                return 0;
            }
            capacity = builderr->assocScratch.capacity ? builderr->assocScratch.capacity : 16;
            while (needed > capacity) {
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
            needed = builderr->associatorScratch.length + extra;
            if (needed <= builderr->associatorScratch.capacity) {
                return 0;
            }
            capacity = builderr->associatorScratch.capacity ? builderr->associatorScratch.capacity : 16;
            while (needed > capacity) {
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
            needed = builderr->wC.length + extra;
            if (needed <= builderr->wC.capacity) {
                return 0;
            }
            capacity = builderr->wC.capacity ? builderr->wC.capacity : 16;
            while (needed > capacity) {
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
    if (builder_ensure_capacity(builderr, x, control) != 0) {
        return -1; // failure
    }
    switch (control) {
        case 0:
            memcpy(builderr->memKeyScratch.data + builderr->memKeyScratch.length, byte, x);
            builderr->memKeyScratch.length += x;
            return 0;
            break;
        case 1:
            memcpy(builderr->associatorScratch.data + builderr->associatorScratch.length, byte, x);
            builderr->associatorScratch.length += x;
            return 0;
            break;
        case 2:
            memcpy(builderr->assocScratch.data + builderr->assocScratch.length, byte, x);
            builderr->assocScratch.length += x;
            return 0;
            break;
        case 3:
            memcpy(builderr->wC.data + builderr->wC.length, byte, x);
            builderr->wC.length += x;
            return 0;
            break;
        default:
            perror("Default error");
            exit(EXIT_FAILURE);
    }
}

// This is an interface for passing a string to append bytes
int builder_append_string(Builder *builderr, char *string, size_t x, int control) {
    return (builder_append_bytes(builderr, string, strlen(string), control));
}
// This is an interface for passing chars to append_bytes
int builder_append_char(Builder *builderr, char c, int control) {
    return (builder_append_bytes(builderr, &c,sizeof(&c), control));
}

// pbuffers appending
int pbuff_ensure_capacity(ParserBuffers *pbuffer, size_t extra, int control)
{
    size_t needed;
    size_t capacity;

    switch (control) {
        case 0: {
            needed = pbuffer->compArray.length + extra;
            if (needed <= pbuffer->compArray.capacity) {
                return 0;
            }
            capacity = pbuffer->compArray.capacity ? pbuffer->compArray.capacity : 16;
            while (needed > capacity) {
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
            needed = pbuffer->compBuffer.length + extra;
            if (needed <= pbuffer->compBuffer..capacity) {
                return 0;
            }
            capacity = pbuffer->compBuffer.capacity ? pbuffer->compBuffer..capacity : 16;
            while (needed > capacity) {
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
            needed = pbuffer->Buffers.length + extra;
            if (needed <= pbuffer->Buffers.capacity) {
                return 0;
            }
            capacity = pbuffer->Buffers.capacity ? pbuffer->Buffers.capacity : 16;
            while (needed > capacity) {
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
            needed = pbuffer->line.length + extra;
            if (needed <= pbuffer->line.capacity) {
                return 0;
            }
            capacity = pbuffer->line.capacity ? pbuffer->line.capacity : 16;
            while (needed > capacity) {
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
            needed = pbuffer->writeTarget.length + extra;
            if (needed <= pbuffer->writeTarget.capacity) {
                return 0;
            }
            capacity = pbuffer->writeTarget.capacity ? pbuffer->writeTarget.capacity : 16;
            while (needed > capacity) {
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
            needed = pbuffer->in_filename.length + extra;
            if (needed <= pbuffer->in_filename.capacity) {
                return 0;
            }
            capacity = pbuffer->in_filename.capacity ? pbuffer->in_filename.capacity : 16;
            while (needed > capacity) {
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
            needed = pbuffer->out_filename.length + extra;
            if (needed <= pbuffer->out_filename.capacity) {
                return 0;
            }
            capacity = pbuffer->out_filename.capacity ? pbuffer->out_filename.capacity : 16;
            while (needed > capacity) {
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
    if (pbuff_ensure_capacity(pbuffers, x, control) != 0) {
        return -1; // failure
    }
    switch (control) {
        case 0:
            memcpy(pbuffers->compArray.data + pbuffers->compArray.length, byte, x);
            pbuffers->compArray.length += x;
            return 0;
            break;
        case 1:
            memcpy(pbuffers->compBuffer.data + pbuffers->compBuffer.length, byte, x);
            pbuffers->compBuffer.length += x;
            return 0;
            break;
        case 2:
            memcpy(pbuffers->Buffers.data + pbuffers->Buffers.length, byte, x);
            pbuffers->Buffers.length += x;
            return 0;
            break;
        case 3:
            memcpy(pbuffers->line.data + pbuffers->line.length, byte, x);
            pbuffers->line.length += x;
            return 0;
            break;
        case 4:
            memcpy(pbuffers->writeTarget.data + pbuffers->writeTarget.length, byte, x);
            pbuffers->writeTarget.length += x;
            return 0;
            break;
        case 5:
            memcpy(pbuffers->in_filename.data + pbuffers->in_filename.length, byte, x);
            pbuffers->in_filename.length += x;
            return 0;
            break;
        case 6:
            memccpy(pbuffers->out_filename.data + pbuffers->out_filename.length, byte, x,);
            pbuffers->out_filename.length += x;
            return 0;
            break;
        default:
            perror("Default error");
            exit(EXIT_FAILURE);
    }
}

//
// This is an interface for passing a string to append bytes
int  pbuff_append_string(ParserBuffers *pbuffers, char *string, size_t x, int control) {
    return (pbuff_append_bytes(pbuffers, string, strlen(string), control));
}
// This is an interface for passing chars to append_bytes
int pbuff_append_char(ParserBuffers *pbuffers, char c, int control) {
    return (pbuff_append_bytes(pbuffers, &c,sizeof(&c), control));
}
