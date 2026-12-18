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

// Input storage
StructFlags struct_flags;

int format_from_export(FILE *export_file, Export *export, int count, int mem_key_idx)
{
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
    if (export_file == NULL || form == NULL ||
        form->memoryKey.data == NULL ||
        (form->associations.length > 0 &&
         form->associations.data == NULL)) {
        return -1;
         }

    (void)count;

    size_t pos = 0;
    Morpheme current;
    int first = 1;

    fprintf(export_file, "\n{'");

    fwrite(form->memoryKey.data, 1,
           form->memoryKey.length, export_file);

    fprintf(export_file, "':{");

    while (extract_morpheme(
        form->associations.data,
        form->associations.length,
        &pos,
        &current
    )) {
        if (!first)
            fputc(COMMA, export_file);

        fwrite(
            form->associations.data + current.start,
            1,
            current.length,
            export_file
        );

        first = 0;
    }

    fprintf(export_file, "};");

    return ferror(export_file) ? -1 : 1;
}

//
// Step Two of the append process, opens the created file
// and collects input which gets placed into the input storage
int terminal_inp(FILE* export_file, InputForm *form, int control) {
    bool return_bool;
    int associator_chk = 0;
    // .nex
    if (control == 0) {
        printf("Memory Key: \n");
        scanf("%s", form->memoryKeyBuffer.data);
        in_append_string(form, form->memoryKeyBuffer.data, form->memoryKeyBuffer.length, memoryKey);
        printf("Assocation Count: \n");
        scanf("%d", form->assocCount);
        for (int i = 0; i < form->assocCount; i++ )
        {
            printf("Enter Associaton");
            scanf("%s", form->associationBuffer.data);
            if (form->associatorBuffer.data[i] == ASSOCIATOR) {
                in_append_string(form, form->associatorBuffer.data, form->associatorBuffer.length, associations);
                free(form->associationBuffer.data);
                // form->found_i and form->found_row are reassigned with every match call
            }
            // handling associations
            in_append_string(form, form->associatorBuffer.data, form->associatorBuffer.length, associators);
            free(form->associationBuffer.data);
            // form->found_i and form->found_row are reassigned with every match call
        }
        // One format call for the entire line
        format(export_file, form, form->assocCount);
        return 0;
    }
    else {
        return -1;
    }

    // .nexc
    if (control == 1) {
        printf("Memory Key: \n");
        scanf("%s", form->memoryKeyBuffer.data);
        // We need to encode the memoryKeyBuffer here and then write the encoded memorykey into
        // the proper spot in inputform
        // struct flag 4 is for the memkeybuffer
        in_append_string(form, form->memoryKeyBuffer.data, form->memoryKeyBuffer.length, memoryKey);
        // form->found_i and form->found_row are reassigned with every match call
        return_bool = terminal_to_nexc_match(form,export_file, memoryKey, form->memoryKey.data[0]);
        // We took encode out of match, and also format out of encode, so they will need handled individually.
        nexc_encode(form, export_file, encodedMemoryKey);
        if (return_bool == false) {
            perror("Match return error");
            exit(EXIT_FAILURE);
        }
        printf("Assocation Count: \n");
        scanf("%d", form->assocCount);
        for (int i = 0; i < form->assocCount; i++ )
        {
            printf("Enter Associaton");
            scanf("%s", form->associationBuffer.data);
            if (form->associatorBuffer.data[i] == ASSOCIATOR) {
                in_append_string(form, form->associatorBuffer.data, form->associatorBuffer.length, associations);
                free(form->associationBuffer.data);
                // form->found_i and form->found_row are reassigned with every match call
                return_bool = terminal_to_nexc_match(form,export_file,associations,form->associations.data);
                // form->found_row + form->found_i is our encoded morpheme
                // the encoded morpheme needs written to file via format
                if (return_bool == false) perror("Match return error!"); exit(EXIT_FAILURE);
            }
            // handling associations
            in_append_string(form, form->associatorBuffer.data, form->associatorBuffer.length, associators);
            free(form->associationBuffer.data);
            // form->found_i and form->found_row are reassigned with every match call
            return_bool = terminal_to_nexc_match(form,export_file,associators,form->associators.data);
            // form->found_row + form->found_i is our encoded morpheme
            // the encoded morpheme needs written to file via format
            if (return_bool == false) perror("Match return error!"); exit(EXIT_FAILURE);
        }
        // One format call for the entire line
        format(export_file, form, form->assocCount);
        return 0;
    }
    else {
        return -1;
    }
}

//
int* count_set(InputForm *form, int *counts)
{
    if (form == NULL || counts == NULL)
        return NULL;

    for (int i = 0; i < 26; i++) {
        counts[i] = 0;

        for (size_t j = 0;
             j < sizeof(valuesMatrix[i]) / sizeof(valuesMatrix[i][0]);
             j++) {

            if (valuesMatrix[i][j] != NULL) {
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
             j < sizeof(valuesMatrix[i]) / sizeof(valuesMatrix[i][0]);
             j++) {

            if (valuesMatrix[i][j] == NULL)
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

            size_t length = strlen(valuesMatrix[i][j]);

            if (in_append_string(
                form, valuesMatrix[i][j], length, 1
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
    // The following variables are establishing the sizes for the arrays within the struct
    size_t sizeAssoc = sizeof(exp->association) / sizeof(exp->association.data[0]);
    size_t sizeAssociators = sizeof(exp->associators) / sizeof(exp->associators.data[0]);
    size_t sizeMemKeys = sizeof(exp->memKey) / sizeof(exp->memKey.data[0]);
    // Control Vars
    bool mem = false;
    // Here we are looping through the arrays individually
    for (int i = 0; i < sizeAssoc; i++) {
        if (i == 0) {

            exp->memKey.data[i] = NAMETOKEN;
            mem = true;
        }
        if (i > 0) {
            if (form->memoryKey.data[i] )
            form->memoryKey[i] = exp->memKey.data[i];
        }
    }
    for (int i = 0; i < sizeAssociators; i++) {
        form->associators[i] = exp->associators.data[i];
    }
    for (int i = 0; i < sizeMemKeys; i++) {
        form->memoryKey[i] = exp->memKey.data[i];
    }
    if (mem == true) {
        return 1;
    }
    if (mem == false) {
        return 0;
    }
}





/*int main() {
    // bool inputBool = false;
    char entry[30];
    runner("Testing2.nex");

    return 0;
}*/
