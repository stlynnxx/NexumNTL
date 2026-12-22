//
// Created by steviexx on 2/28/26.
//
#include "../main.h"
#include "Lexer.h"
#include "lexerhelpers.h"
#include "../Parser/Parser.h"
#include "../Parser/parserhelpers.h"
#include "../Compressor/compressorhelpers.h"
#include <ctype.h>
#include <limits.h>

#include "../SymbolTable/SymbolTable.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

// Macros
#define MAX_ASSOC 200
#define MAX_ASSOC_LEN 200
#define ROW 20
#define COLUMN 20


// This is for loading the nexfile from storage
int loadNexFile(FILE *fp, MemoryFileLoad *load) {
    if (!fp || !load) return -1;
    load->mainArray.length = 0;
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (lex_append_char(&load->mainArray, (char)ch)) return -1;
    }
    return ferror(fp) ? -1 : 1;
}

// Checking wC for debugging
void wCCheck(char wC, char location[30]) {
    printf("wC Check %s: %c\n", location, wC);
}
char setr(MemoryFileLoad *load, char wC, int index) {
    (void)wC;
    if (!load || index < 0 || (size_t)index >= load->mainArray.length) return '\0';
    return load->mainArray.data[index];
}
// The associatons loop
void lex_associations(char wC, MemoryFileLoad *split, Organizer *organizer,int incrementIdx) {
    if (!split || !organizer || incrementIdx < 0 || incrementIdx == INT_MAX) return;
    if (wC == NAMETOKEN) incrementIdx++;
    while ((size_t)incrementIdx < split->mainArray.length &&
           (isalnum((unsigned char)(wC = setr(split, wC, incrementIdx))) || wC == '_')) {
        if (lex_append_char(&organizer->associations, wC)) return;
        if (incrementIdx == INT_MAX) return;
        incrementIdx++;
    }
} // End of the associations loop



int lenChecker(int val1, int val2) {
    if (val1 == val2) {

    }
    if (val1 != val2) {
        return 1;
    }
    return 0;
}
void associator(char wC, MemoryFileLoad *load, Organizer *organizer, int incrementIdx) {
    if (!load || !organizer || incrementIdx < 0 || incrementIdx == INT_MAX) return;
    if (wC == ASSOCIATOR) incrementIdx++;
    while ((size_t)incrementIdx < load->mainArray.length &&
           (isalnum((unsigned char)(wC = setr(load, wC, incrementIdx))) || wC == '_')) {
        if (lex_append_char(&organizer->workingAssociators, wC)) return;
        if (organizer->tracker == INT_MAX || incrementIdx == INT_MAX) return;
        organizer->tracker++;
        incrementIdx++;
    }
}
void crawl(InputForm *form, int intype) {
    (void)form;
    (void)intype;
    fprintf(stderr, "Legacy lexer routing is not implemented; use run()'s file or terminal route.\n");
}
void crawler(FILE *fp) {
    MemoryFileLoad load = {0};
    load_init(&load);
    Organizer *breakdown = breakdown_init();
    ParserBuffers *pbuffers = pbuffers_init();
    InputForm *form = input_init();
    if (!breakdown || !pbuffers || !form || loadNexFile(fp, &load) < 0) goto cleanup;
    for (size_t i = 0; i < load.mainArray.length; i++) {
        char c = load.mainArray.data[i];
        if (!pbuffers->line.length && isspace((unsigned char)c)) continue;
        if (pbuff_append_char(pbuffers, c, 3)) goto cleanup;
        if (c == SEMICOLON) {
            if (line_parse(NULL, pbuffers, form, NULL)) goto cleanup;
            breakdown->memoryKey.length = breakdown->associations.length = breakdown->workingAssociators.length = 0;
            if (lex_append_bytes(&breakdown->memoryKey, form->memoryKey.data, form->memoryKey.length) ||
                lex_append_bytes(&breakdown->associations, form->associations.data, form->associations.length) ||
                lex_append_bytes(&breakdown->workingAssociators, form->associators.data, form->associators.length)) goto cleanup;
            pbuffers->line.length = 0;
            pbuffers->line.data[0] = '\0';
        }
    }
    if (pbuffers->line.length) fprintf(stderr, "Incomplete NTL record.\n");
cleanup:
    load_free(&load);
    breakdown_free(breakdown);
    pbuff_free(pbuffers);
    input_free(form);
}

void lexer_run_interface(InputForm *form, int intype) {
    crawl(form,intype);
}


