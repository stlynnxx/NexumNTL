//
// Created by steviexx on 3/11/26.
//

#include "SourceGenerator.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "SGhelpers.h"
#include "../Lexer/Lexer.h"
#include "../SymbolTable/SymbolTable.h"
#include "../Parser/Parser.h"
#include "../Parser/parserhelpers.h"
#include "../Compressor/compressorhelpers.h"
#include "../mainhelpers.h"
#include <limits.h>

// Input storage
StructFlags struct_flags;

int format_from_export(FILE *export_file, Export *export, int count, int mem_key_idx)
{
    (void)count;
    if (export_file == NULL || export == NULL ||
        export->memKey.data == NULL ||
        export->association.data == NULL ||
        mem_key_idx < 0 ||
        (size_t)mem_key_idx >= export->memKey.length)
    {
        return -1;
    }

    // Opening memory key
    if (fprintf(export_file, "\n{'") < 0)
        return -1;

    // Write memory key from the specified offset
    size_t mem_key_length = export->memKey.length - (size_t)mem_key_idx;

    if (fwrite(export->memKey.data + mem_key_idx, 1,
               mem_key_length, export_file) != mem_key_length)
        return -1;

    // Open associations
    if (fprintf(export_file, "':{") < 0)
        return -1;

    // Write association buffer
    if (fwrite(export->association.data, 1,
               export->association.length, export_file)
        != export->association.length)
        return -1;

    // Close memory key and association structure
    if (fprintf(export_file, "}};") < 0)
        return -1;

    if (ferror(export_file))
        return -1;

    return 1;
}
//
int extract_morpheme(const char *data, size_t data_len,
                     size_t *position, Morpheme *morpheme)
{
    if (data == NULL || position == NULL || morpheme == NULL)
        return 0;

    if (*position >= data_len)
        return 0;

    size_t start = *position;
    size_t end = start;

    while (end < data_len && data[end] != COMMA) {
        end++;
    }

    morpheme->start = start;
    morpheme->length = end - start;

    *position = (end < data_len) ? end + 1 : end;

    return 1;
}
//
// This is what is actually being appended to the file
int format(FILE *export_file, InputForm *form, int count)
{
    if (!export_file || !form || !form->memoryKey.length || !form->memoryKey.data ||
        (form->associations.length && !form->associations.data)) return -1;
    (void)count;
    if (fprintf(export_file, "\n{'") < 0 ||
        fwrite(form->memoryKey.data, 1, form->memoryKey.length, export_file) != form->memoryKey.length ||
        fprintf(export_file, "':{") < 0) return -1;
    size_t pos = 0;
    Morpheme current;
    int first = 1;
    while (extract_morpheme(form->associations.data, form->associations.length, &pos, &current)) {
        if (!current.length) return -1;
        const char *term = form->associations.data + current.start;
        int quoted = term[0] != ASSOCIATOR;
        if (!first && fputc(COMMA, export_file) == EOF) return -1;
        if (quoted && fputc(NAMETOKEN, export_file) == EOF) return -1;
        if (fwrite(term, 1, current.length, export_file) != current.length) return -1;
        if (quoted && fputc(NAMETOKEN, export_file) == EOF) return -1;
        first = 0;
    }
    return fprintf(export_file, "}};") < 0 || ferror(export_file) ? -1 : 1;
}

//
// Step Two of the append process, opens the created file
// and collects input which gets placed into the input storage
int terminal_inp(FILE* export_file, InputForm *form, int control) {
    if (!export_file || !form || (control != 0 && control != 1)) return -1;
    int result = -1;
    size_t matrix_before[26];
    matrix_checkpoint(matrix_before);
    char *line = NULL;
    size_t capacity = 0;

    form->memoryKey.length = form->associations.length = form->associators.length = 0;
    form->memoryKey.data[0] = form->associations.data[0] = form->associators.data[0] = '\0';
    form->encoded_memoryKey.length = form->encoded_associations.length = form->encoded_associators.length = 0;
    printf("Memory Key: \n");
    fflush(stdout);
    ssize_t read = getline(&line, &capacity, stdin);
    if (read < 0 || memchr(line, 0, (size_t)read)) goto cleanup;
    line[strcspn(line, "\r\n")] = '\0';
    if (!isalpha((unsigned char)line[0])) goto cleanup;
    for (size_t j = 0; line[j]; j++)
        if (!isalnum((unsigned char)line[j]) && line[j] != '_') goto cleanup;
    if (in_append_string(form, line, strlen(line), memoryKey)) goto cleanup;

    if (control == 1) {
        if (!terminal_to_nexc_match(form, export_file, memoryKey, line[0], false) ||
            nexc_encode(form, export_file, encodedMemoryKey)) goto cleanup;
    }
    form->assocCount = read_choice("Association Count: \n", 0, INT_MAX);
    if (form->assocCount < 0) goto cleanup;
    for (int i = 0; i < form->assocCount; i++) {
        printf("Enter Association: ");
        fflush(stdout);
        read = getline(&line, &capacity, stdin);
        if (read < 0 || memchr(line, 0, (size_t)read)) goto cleanup;
        line[strcspn(line, "\r\n")] = '\0';
        bool is_associator = line[0] == ASSOCIATOR;
        const char *term = line + is_associator;
        if (!isalpha((unsigned char)term[0])) goto cleanup;
        for (size_t j = 0; term[j]; j++)
            if (!isalnum((unsigned char)term[j]) && term[j] != '_') goto cleanup;

        if (is_associator) {
            if (form->associators.length && in_append_char(form, COMMA, associators)) goto cleanup;
            if (in_append_string(form, term, strlen(term), associators)) goto cleanup;
        }

        if (form->associations.length && in_append_char(form, COMMA, associations)) goto cleanup;
        if (control == 0) {
            if (in_append_string(form, line, strlen(line), associations)) goto cleanup;
        } else {
            // Match only this term; the aggregate association buffer is not a morpheme.
            form->associationBuffer.length = 0;
            if (in_append_string(form, term, strlen(term), associationBuffer) ||
                !terminal_to_nexc_match(form, export_file, associationBuffer, term[0], false)) goto cleanup;
            if (is_associator && in_append_char(form, ASSOCIATOR, associations)) goto cleanup;
            if (nexc_encode(form, export_file, associations)) goto cleanup;
        }
    }
    if (control == 1) {
        form->memoryKey.length = 0;
        if (in_append_bytes(form, form->encoded_memoryKey.data, form->encoded_memoryKey.length, memoryKey)) goto cleanup;
    }
    result = format(export_file, form, form->assocCount) < 0 ? -1 : 0;
cleanup:
    if (result != 0) matrix_rollback(matrix_before);
    free(line);
    return result;
}

//
int* count_set(InputForm *form, int *counts)
{
    if (form == NULL || counts == NULL)
        return NULL;

    for (int i = 0; i < 26; i++) {
        counts[i] = 0;

        for (size_t j = 0;
             j < valuesMatrix.row[i].count;
             j++) {

            if (valuesMatrix.row[i].cols[j].data != NULL) {
                counts[i]++;
            }
             }
    }

    return counts;
}

//
int usrmor_input(FILE *fp, InputForm *form)
{
    if (fp == NULL || form == NULL)
        return -1;

    int counts[26] = {0};

    const char letters[26] = {
        'A', 'B', 'C', 'D', 'E', 'F', 'G',
        'H', 'I', 'J', 'K', 'L', 'M', 'N',
        'O', 'P', 'Q', 'R', 'S', 'T', 'U',
        'V', 'W', 'X', 'Y', 'Z'
    };

    if (count_set(form, counts) == NULL)
        return -1;

    for (int i = 0; i < 26; i++) {

        if (counts[i] == 0)
            continue;

        // Reset the buffers for this record.
        form->memoryKey.length = 0;
        form->associations.length = 0;

        // Assign the memory key.
        if (in_append_bytes(form, &letters[i], 1, 0) != 0)
            return -1;

        // Load this row's morphemes.
        for (size_t j = 0;
             j < valuesMatrix.row[i].count;
             j++) {

            if (valuesMatrix.row[i].cols[j].data == NULL)
                continue;

            // Add a delimiter before every entry except the first.
            if (form->associations.length > 0) {
                char delimiter = COMMA;

                if (in_append_bytes(
                    form, &delimiter, 1, 1
                ) != 0) {
                    return -1;
                }
            }

            size_t length = strlen(valuesMatrix.row[i].cols[j].data);

            if (in_append_string(
                form, valuesMatrix.row[i].cols[j].data, length, 1
            ) != 0) {
                return -1;
            }
             }

        // Write this letter's record.
        if (format(fp, form, counts[i]) == -1)
            return -1;
    }

    return 1;
}

int nexc(FILE *fp, InputForm *form, Export *exp) {
    if (!fp || !form || !exp) return -1;
    return format_from_export(fp, exp, exp->assocCount, 0);
}





/*int main() {
    // bool inputBool = false;
    char entry[30];
    runner("Testing2.nex");

    return 0;
}*/
