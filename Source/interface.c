//
// Created by steviexx on 12/22/26.
//
#include "main.h"
#include "SymbolTable/SymbolTable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

int main(void)
{
    char vocab_file_name[256] = "test.nex";
    char output[8192] = {0};

    int result = run(
        ENGRAM_CREATE,
        NULL,
        NULL,
        0,
        0,
        output,
        sizeof(output),
        vocab_file_name
    );

    if (result != 0) {
        fprintf(stderr, "Engram creation failed.\n");
        main_general_cleanup();
        return EXIT_FAILURE;
    }

    EngramExportHeader header;

    memcpy(&header, output, sizeof(header));

    printf("Engram trie successfully created!\n");
    printf("Export version: %" PRIu32 "\n", header.version);
    printf("Store count: %" PRIu64 "\n", header.store_count);
    printf("Total export size: %" PRIu64 " bytes\n",
           header.total_size);
    if (header.total_size <= sizeof(output)) {
        FILE *fp = fopen("Data/Export/test.engram", "wb");

        if (fp == NULL) {
            perror("Engram export file");
        } else {
            size_t written = fwrite(
                output, 1, header.total_size, fp
            );

            int close_result = fclose(fp);

            if (written == header.total_size && close_result == 0) {
                printf("Engram export saved successfully.\n");
            } else {
                fprintf(stderr, "Engram export write failed.\n");
            }
        }
    }

    main_general_cleanup();

    return EXIT_SUCCESS;
}