//
// Created by steviexx on 9/27/26.
//
#include "../SymbolTable/SymbolTable.h"
#include "compressorhelpers.h"
#include "../Parser/parserhelpers.h"
#include "../Parser/Parser.h"
#include "../SourceGenerator/SGruninterface.h"
#include "../mainhelpers.h"
#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <limits.h>
#include "../SourceGenerator/SGhelpers.h"

/*InputForm* in_init() {
    Input *in = malloc(sizeof(Input));
    in->buffer.capacity = 0;
    in->buffer.length = 0;
    in->terminalInput.length = 0;
    in->terminalInput.capacity = 0;
    in->buffer.Data = malloc(32);
    in->terminalInput.Data = malloc(32);
    if (!in->buffer.capacity || !in->buffer.Data || !in->buffer.length || !in->terminalInput.capacity || !in->terminalInput.Data || !in->terminalInput.length) {
        perror("in_init error");
        exit(-1);
    }
    return in;
}*/

VocabForm* vocab_form_init(void) {
    return calloc(1, sizeof(VocabForm));
}

int comp_ensure_capacity(InputForm *form, size_t extra) {
    return in_ensure_capacity(form, extra, terminal_input);
}

//
long get_file_size(FILE *in_file) {
    if (!in_file || fseek(in_file, 0, SEEK_END)) return -1;
    long size = ftell(in_file);
    if (fseek(in_file, 0, SEEK_SET)) return -1;
    return size;
}

int carryover_associator(
    VocabForm *vocab_form,
    const char *associator
) {
    if (vocab_form == NULL || associator == NULL) {
        return -1;
    }

    size_t length = strlen(associator);

    // Allocate the replacement before touching the existing buffer.
    if (length == SIZE_MAX) {
        return -1;
    }

    char *copy = malloc(length + 1);

    if (copy == NULL) {
        return -1;
    }

    memcpy(copy, associator, length + 1);

    // Replace the parent morpheme only after allocation succeeds.
    free(vocab_form->parent_morpheme.data);

    vocab_form->parent_morpheme.data = copy;
    vocab_form->parent_morpheme.length = length;
    vocab_form->parent_morpheme.capacity = length + 1;

    return 0;
}

// Universal buffer functions
void buffer_reset(DynamicBuffers *buffer) {
    if (buffer == NULL) return;

    buffer->length = 0;

    if (buffer->data != NULL && buffer->capacity > 0) {
        buffer->data[0] = '\0';
    }
}

int buffer_append(DynamicBuffers *buffer,
                  const char *data,
                  size_t length) {

    if (buffer == NULL || data == NULL) {
        return -1;
    }

    if (buffer->length == SIZE_MAX || length > SIZE_MAX - buffer->length - 1) {
        return -1;
    }

    size_t required = buffer->length + length + 1;

    if (required > buffer->capacity) {
        char *temp = realloc(buffer->data, required);

        if (temp == NULL) {
            return -1;
        }

        buffer->data = temp;
        buffer->capacity = required;
    }

    memcpy(buffer->data + buffer->length, data, length);

    buffer->length += length;
    buffer->data[buffer->length] = '\0';

    return 0;
}

void vocab_form_reset(VocabForm *vocab_form) {
    if (vocab_form == NULL) return;

    buffer_reset(&vocab_form->parent_morpheme);
    buffer_reset(&vocab_form->associator);
    buffer_reset(&vocab_form->association);

    buffer_reset(&vocab_form->memkey_ID);
    buffer_reset(&vocab_form->associator_ID);
    buffer_reset(&vocab_form->association_ID);
}

int engram_id_build(EngramStore *store, Engram *engram, VocabForm *vocab_form) {
    if (store == NULL || engram == NULL || vocab_form == NULL) {
        return -1;
    }

    if (store->store_id.length == SIZE_MAX || !store->store_id.data) return -1;
    size_t required = store->store_id.length + 1;
    free(engram->id.data);
    engram->id.data = malloc(required);
    if (engram->id.data == NULL) {
        return -1;
    }
    engram->id.capacity = required;
    engram->id.length = 0;
    // Appending Store ID
    memcpy(engram->id.data,store->store_id.data,store->store_id.length);
    engram->id.length = store->store_id.length;
    engram->id.data[engram->id.length] = '\0';
    // Branch ID

    char branch_id[32];

    int result = snprintf(
        branch_id,
        sizeof(branch_id),
        "B%02u",
        store->branch_number
    );

    if (result < 0 || (size_t)result >= sizeof(branch_id)) {
        return -1;
    }

    // Expanding for Branch ID
    size_t branch_length = (size_t)result;
    if (engram->id.length == SIZE_MAX || branch_length > SIZE_MAX - engram->id.length - 1) return -1;
    required = engram->id.length + branch_length + 1;
    char *temp = realloc(engram->id.data, required);
    if (temp == NULL) {
        return -1;
    }
    engram->id.data = temp;
    engram->id.capacity = required;
    memcpy(engram->id.data + engram->id.length,branch_id,branch_length);
    engram->id.length += branch_length;
    engram->id.data[engram->id.length] = '\0';
    return 0;
}

int engram_build(EngramStore *store, VocabForm *vocab_form) {
    if (store == NULL || vocab_form == NULL) {
        return -1;
    }

    if (store->count >= store->capacity) {
        return -1;
    }

    if (vocab_form->parent_morpheme.length == 0) {
        return -1;
    }

    // Engram creation
    Engram *engram = engram_create(store);

    if (engram == NULL) {
        return -1;
    }

    // Memory key population
    if (engram_append(vocab_form->parent_morpheme.data,engram,Engram_Memkey)) return -1;
    // Association population
    if (engram_append(vocab_form->association.data,engram,Engram_Association)) return -1;
    // Associator population
    if (engram_append(vocab_form->associator.data,engram,Engram_Associator)) return -1;
    // Identifier construction
    if (engram_id_build(store, engram, vocab_form) != 0) {
        return -1;
    }
    // Memory key ID
    if (buffer_append(
        &engram->id,
        vocab_form->memkey_ID.data,
        vocab_form->memkey_ID.length
    ) != 0) {
        return -1;
    }
    // Association ID
    if (vocab_form->association_ID.length > 0) {
        if (buffer_append(
            &engram->id,
            vocab_form->association_ID.data,
            vocab_form->association_ID.length
        ) != 0) {
            return -1;
        }
    }
    // Associator ID
    if (vocab_form->associator_ID.length > 0) {
        if (buffer_append(&engram->id, "@", 1) != 0) {
            return -1;
        }

        if (buffer_append(
            &engram->id,
            vocab_form->associator_ID.data,
            vocab_form->associator_ID.length
        ) != 0) {
            return -1;
        }
    }
    return 0;
}


const char *generate_ID(VocabForm *vocab_form, int control) {
    if (vocab_form == NULL) {
        return NULL;
    }

    switch (control) {
        case Engram_Memkey:
            return valuesSearch(
                vocab_form->parent_morpheme.data
            );

        case Engram_Association:
            return valuesSearch(
                vocab_form->association.data
            );

        case Engram_Associator:
            return valuesSearch(
                vocab_form->associator.data
            );

        default:
            return NULL;
    }
}

int vocab_form_free(VocabForm *vocab_form) {
    if (!vocab_form) return -1;
    free(vocab_form->parent_morpheme.data);
    free(vocab_form->association.data);
    free(vocab_form->associator.data);
    free(vocab_form->memkey_ID.data);
    free(vocab_form->association_ID.data);
    free(vocab_form->associator_ID.data);
    free(vocab_form);
    return 0;
}

EngramStore *vocab_file_parse_mode(FILE *vocab_file,unsigned int store_number, bool encoded) {
    if (!vocab_file) return NULL;
    size_t matrix_before[26];
    matrix_checkpoint(matrix_before);
    VocabForm *vocab_form = vocab_form_init();
    InputForm *form = input_init();
    ParserBuffers *pbuffers = pbuffers_init();
    Export *export = export_form_init();
    EngramStore *engram_store = engram_store_init(store_number);
    if (!vocab_form || !form || !pbuffers || !export || !engram_store) goto failure;

    int workingChar;
    while ((workingChar = fgetc(vocab_file)) != EOF) {
        if (!pbuffers->line.length && isspace((unsigned char)workingChar)) continue;
        if (pbuff_append_char(pbuffers, (char)workingChar, 3)) goto failure;
        if (workingChar != SEMICOLON) continue;

        if (line_parse_mode(export, pbuffers, form, NULL, encoded) != 0) goto failure;
        vocab_form_reset(vocab_form);
        if (vocab_append_bytes(vocab_form, form->memoryKey.data, form->memoryKey.length, Engram_Memkey) ||
            vocab_append_bytes(vocab_form, form->associations.data, form->associations.length, Engram_Association) ||
            vocab_append_bytes(vocab_form, form->associators.data, form->associators.length, Engram_Associator) ||
            vocab_append_bytes(vocab_form, form->encoded_memoryKey.data, form->encoded_memoryKey.length, Engram_memkeyID) ||
            vocab_append_bytes(vocab_form, form->encoded_associations.data, form->encoded_associations.length, Engram_associationID) ||
            vocab_append_bytes(vocab_form, form->encoded_associators.data, form->encoded_associators.length, Engram_associatorID) ||
            engram_build(engram_store, vocab_form)) goto failure;

        if (engram_store->branch_number == UINT_MAX) goto failure;
        engram_store->branch_number++;
        buffer_reset(&pbuffers->line);
    }
    if (ferror(vocab_file) || pbuffers->line.length) goto failure;
    vocab_form_free(vocab_form);
    input_free(form);
    pbuff_free(pbuffers);
    export_form_free(export);
    return engram_store;

failure:
    fprintf(stderr, "Vocabulary file parsing failed.\n");
    vocab_form_free(vocab_form);
    input_free(form);
    pbuff_free(pbuffers);
    export_form_free(export);
    engram_store_free(engram_store);
    matrix_rollback(matrix_before);
    return NULL;
}

//
EngramStore *vocab_file_parse(FILE *vocab_file,unsigned int store_number) {
    return vocab_file_parse_mode(vocab_file, store_number, false);
}

/* Parse one complete record. With no Export, collect raw terms for matrix loading.
 * With an Export, match and encode each completed term before formatting. */
int line_parse_mode(Export *export, ParserBuffers *pbuffers, InputForm *form, FILE *export_file, bool encoded)
{
    if (!pbuffers || !form || !pbuffers->line.data) return -1;
    size_t matrix_before[26];
    matrix_checkpoint(matrix_before);
    const char *line = pbuffers->line.data;
    size_t n = pbuffers->line.length;
    size_t i = 0;
    int control = memoryKey;
    bool first = true;
    bool quoted = true;

    buffer_reset(&form->memoryKey);
    buffer_reset(&form->associations);
    buffer_reset(&form->associators);
    buffer_reset(&form->encoded_memoryKey);
    buffer_reset(&form->encoded_associations);
    buffer_reset(&form->encoded_associators);
    form->assocCount = 0;
    if (export) {
        buffer_reset(&export->memKey);
        buffer_reset(&export->association);
        buffer_reset(&export->associators);
        buffer_reset(&export->encodedMorpheme);
        export->assocCount = 0;
    }

    // Whitespace is permitted only between tokens; quoted terms are nonempty.
    while (i < n && isspace((unsigned char)line[i])) i++;
    if (i == n || line[i++] != OPENBRACE) goto malformed;

    for (;;) {
        while (i < n && isspace((unsigned char)line[i])) i++;
        if (i == n) goto malformed;
        if (control != memoryKey) {
            if (line[i] == CLOSEBRACE && first) break;
            control = line[i] == ASSOCIATOR ? associators : associations;
            if (control == associators) i++;
        }
        quoted = i < n && line[i] == NAMETOKEN;
        if (quoted) i++;
        else if (control != associators) goto malformed;

        size_t start = i;
        while (i < n && (isalnum((unsigned char)line[i]) || line[i] == '_')) i++;
        if (i == start || !isalpha((unsigned char)line[start])) goto malformed;
        size_t length = i - start;
        const char *term = line + start;
        if (encoded) {
            int row = line[start] - 'A';
            if (row < 0 || row >= 26) goto malformed;
            const char *decoded = NULL;
            for (size_t col = 0; col < valuesMatrix.row[row].count; col++) {
                const char *code = encodedMatrix.row[row].cols[col].data;
                if (valuesMatrix.row[row].cols[col].data && code && strlen(code) == length && memcmp(code, term, length) == 0) {
                    decoded = valuesMatrix.row[row].cols[col].data;
                    break;
                }
            }
            if (!decoded) {
                fprintf(stderr, "Encoded morpheme is not present in the loaded matrix.\n");
                goto malformed;
            }
            term = decoded;
            length = strlen(decoded);
        }
        if (quoted && (i == n || line[i++] != NAMETOKEN)) goto malformed;

        DynamicBuffers *raw = control == memoryKey ? &form->memoryKey :
                              control == associations ? &form->associations : &form->associators;
        if (raw->length && in_append_char(form, COMMA, control)) goto malformed;
        if (in_append_bytes(form, term, length, control)) goto malformed;

        if (export) {
            buffer_reset(&pbuffers->Buffers);
            buffer_reset(&export->encodedMorpheme);
            if (pbuff_append_bytes(pbuffers, (char *)term, length, 2) ||
                !match(export, form, export_file, control, pbuffers)) goto malformed;
            DynamicBuffers *code = &export->encodedMorpheme;
            if (!code->length) goto malformed;
            if (control == memoryKey) {
                if (infile_to_nexc_exp_append_bytes(export, (unsigned char *)code->data, code->length, 0) ||
                    in_append_bytes(form, code->data, code->length, encodedMemoryKey)) goto malformed;
            } else {
                if (!first && infile_to_nexc_exp_append_bytes(export, (unsigned char *)",", 1, 1)) goto malformed;
                if (control == associators) {
                    if (form->encoded_associators.length &&
                        in_append_char(form, ASSOCIATOR, encodedAssociators)) goto malformed;
                    if (in_append_bytes(form, code->data, code->length, encodedAssociators) ||
                        infile_to_nexc_exp_append_bytes(export, (unsigned char *)"@", 1, 1) ||
                        infile_to_nexc_exp_append_bytes(export, (unsigned char *)code->data, code->length, 2)) goto malformed;
                } else {
                    if (in_append_bytes(form, code->data, code->length, encodedAssociations) ||
                        infile_to_nexc_exp_append_bytes(export, (unsigned char *)"'", 1, 1)) goto malformed;
                }
                if (infile_to_nexc_exp_append_bytes(export, (unsigned char *)code->data, code->length, 1)) goto malformed;
                if (control == associations &&
                    infile_to_nexc_exp_append_bytes(export, (unsigned char *)"'", 1, 1)) goto malformed;
            }
        }

        while (i < n && isspace((unsigned char)line[i])) i++;
        if (control == memoryKey) {
            if (i == n || line[i++] != COLON) goto malformed;
            while (i < n && isspace((unsigned char)line[i])) i++;
            if (i == n || line[i++] != OPENBRACE) goto malformed;
            control = associations;
        } else {
            if (form->assocCount == INT_MAX) goto malformed;
            form->assocCount++;
            first = false;
            if (i < n && line[i] == CLOSEBRACE) break;
            if (i == n || line[i++] != COMMA) goto malformed;
        }
    }

    if (i == n || line[i++] != CLOSEBRACE) goto malformed;
    while (i < n && isspace((unsigned char)line[i])) i++;
    if (i == n || line[i++] != CLOSEBRACE) goto malformed;
    while (i < n && isspace((unsigned char)line[i])) i++;
    if (i == n || line[i++] != SEMICOLON) goto malformed;
    while (i < n && isspace((unsigned char)line[i])) i++;
    if (i != n) goto malformed;
    if (export) export->assocCount = form->assocCount;
    return 0;

malformed:
    matrix_rollback(matrix_before);
    fprintf(stderr, "Invalid NTL record or unencodable morpheme at byte %zu.\n", i);
    return -1;
}

int line_parse(Export *export, ParserBuffers *pbuffers, InputForm *form, FILE *export_file) {
    return line_parse_mode(export, pbuffers, form, export_file, false);
}

void input_form_line_parse(InputForm *form, FILE *export_file) {
    if (!form) return;
    ParserBuffers *pbuffers = pbuffers_init();
    if (!pbuffers) return;
    if (pbuff_append_bytes(pbuffers, form->wC.data, form->wC.length, 3) == 0)
        (void)line_parse(NULL, pbuffers, form, export_file);
    pbuff_free(pbuffers);
}

//
int pbuffer_line_clear(ParserBuffers *pbuffers) {
    if (!pbuffers) return -1;
    buffer_reset(&pbuffers->line);
    return 0;
}







FILE* init_export(InputForm *form) {
    return form && form->output_filename.length ? fopen(form->output_filename.data, "w") : NULL;
}

//
int append_file_to_buffers(Export* export,FILE* in_file,FILE* export_file,ParserBuffers *pbuffers,InputForm *form,size_t file_size) {
    (void)file_size;
    if (!export || !in_file || !export_file || !pbuffers || !form) return -1;
    int workingChar;
    while ((workingChar = fgetc(in_file)) != EOF) {
        if (!pbuffers->line.length && isspace((unsigned char)workingChar)) continue;
        if (pbuff_append_char(pbuffers, (char)workingChar, 3)) return -1;
        if (workingChar == SEMICOLON) {
            if (line_parse(export, pbuffers, form, export_file) ||
                send_to_generator(export, export_file) < 0) return -1;
            pbuffer_line_clear(pbuffers);
        }
    }
    return ferror(in_file) || pbuffers->line.length ? -1 : 0;
}

//
int comp_open_file(InputForm *form,FILE* in_file,FILE* export_file,ParserBuffers *pbuffers, int output) {
    if (!form || !in_file || !export_file || !pbuffers || output != 1) return -1;
    Export *export_form = export_form_init();
    if (!export_form) return -1;
    size_t matrix_before[26];
    matrix_checkpoint(matrix_before);
    int result = append_file_to_buffers(export_form, in_file, export_file, pbuffers, form, 0);
    if (result != 0) matrix_rollback(matrix_before);
    export_form_free(export_form);
    return result;
}

//
int comp_from_file_append_bytes(InputForm *form,ParserBuffers *pbuffers, FILE* in_file, FILE* export_file,int output) {
    //  We are appending the file to pbuffers
    int cofr;
    cofr = comp_open_file(form,in_file,export_file, pbuffers, output);
    if (cofr != 0) {
        return -1;
    }
    return 0;
}
// append_bytes is for appending raw bytes from the given input
int comp_append_bytes(Unencoded *unencoded, InputForm *in) {
    if (!unencoded || !in) return -1;
    return usr_append_bytes(unencoded, in->terminal_input.data, in->terminal_input.length);
}

/* The active entry point is comp_append_bytes; values_append_string
 * belongs to SymbolTable. */


int explore_dir(const char* dir_path, const char* extension, char*** results, int* count) {
    if (!results || !count) return -1;
    FileList list = {0};
    int result = scan_directory(dir_path, extension, &list);
    *results = list.entries;
    *count = list.count;
    return result;
}



int vocab_ensure_capacity(VocabForm *vocab_form,size_t extra, int control_flag) {

    if (vocab_form == NULL) {
        return -1;
    }

    DynamicBuffers *buffer = NULL;

    switch (control_flag) {
        case Engram_Memkey: {
            buffer = &vocab_form->parent_morpheme;
            break;
        }

        case Engram_Association: {
            buffer = &vocab_form->association;
            break;
        }

        case Engram_Associator: {
            buffer = &vocab_form->associator;
            break;
        }
        case Engram_memkeyID: {
            buffer = &vocab_form->memkey_ID;
            break;
        }
        case Engram_associatorID: {
            buffer = &vocab_form->associator_ID;
            break;
        }
        case Engram_associationID: {
            buffer = &vocab_form->association_ID;
            break;
        }
        default:
            return -1;
    }

    // Prevent overflow when calculating required capacity.
    if (buffer->length == SIZE_MAX ||
        extra > SIZE_MAX - buffer->length - 1) {
        return -1;
        }

    // Include one byte for the null terminator.
    size_t needed = buffer->length + extra + 1;

    if (needed <= buffer->capacity) {
        return 0;
    }

    size_t capacity = buffer->capacity ? buffer->capacity : 16;

    while (capacity < needed) {
        if (capacity > SIZE_MAX / 2) {
            capacity = needed;
            break;
        }

        capacity *= 2;
    }

    char *tmp = realloc(buffer->data, capacity);

    if (tmp == NULL) {
        return -1;
    }

    buffer->data = tmp;
    buffer->capacity = capacity;

    return 0;
}

int vocab_append_bytes(VocabForm *vocab_form, const void *bytes, size_t length, int control_flag) {
    if (vocab_form == NULL || (bytes == NULL && length > 0)) {
        return -1;
    }

    DynamicBuffers *buffer = NULL;

    switch (control_flag) {
        case Engram_Memkey: {
            buffer = &vocab_form->parent_morpheme;
            break;
        }

        case Engram_Association: {
            buffer = &vocab_form->association;
            break;
        }

        case Engram_Associator: {
            buffer = &vocab_form->associator;
            break;
        }
        case Engram_memkeyID: {
            buffer = &vocab_form->memkey_ID;
            break;
        }
        case Engram_associatorID: {
            buffer = &vocab_form->associator_ID;
            break;
        }
        case Engram_associationID: {
            buffer = &vocab_form->association_ID;
            break;
        }
        default:
            return -1;
    }

    if (vocab_ensure_capacity(vocab_form, length, control_flag) != 0) {
        return -1;
    }

    if (length > 0) {
        memcpy(buffer->data + buffer->length, bytes, length);
    }

    buffer->length += length;

    // Keep the buffer usable as a C string.
    buffer->data[buffer->length] = '\0';

    return 0;
}

int vocab_append_string(VocabForm *vocab_form, const char *string, int control_flag) {
    return string ? vocab_append_bytes(vocab_form, string, strlen(string), control_flag) : -1;
}