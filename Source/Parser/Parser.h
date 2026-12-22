//
// Created by steviexx on 3/31/26.
//

#ifndef PARSER_H

#define PARSER_H
#include "../SymbolTable/SymbolTable.h"

#include "../Lexer/Lexer.h"
#include "../SourceGenerator/SourceGenerator.h"
#include "../SymbolTable/SymbolTable.h"
#include "../Lexer/lexerhelpers.h"
#include "../SourceGenerator/SGhelpers.h"
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <stddef.h>
int prun();

//
typedef struct {
    DynamicBuffers in_filename;
    DynamicBuffers out_filename;
    DynamicBuffers compArray;
    DynamicBuffers compBuffer;
    DynamicBuffers Buffers;
    DynamicBuffers line;
    DynamicBuffers writeTarget;
}ParserBuffers;

typedef struct Export {
    int assocCount;
    DynamicBuffers association;
    DynamicBuffers associators;
    DynamicBuffers memKey;
    DynamicBuffers encodedMorpheme;

    DynamicBuffers memoryKeyScratch;
    DynamicBuffers associationScratch;
    DynamicBuffers associatorScratch;

} Export;

typedef enum {
    UNSET = -1,
    FALSE = 0,
    TRUE = 1
} LineParseFlags;

extern Export *parser_export;

typedef struct {

    DynamicBuffers assocScratch;
    DynamicBuffers associatorScratch;
    DynamicBuffers memKeyScratch;
    DynamicBuffers wC;
} Builder;

Export* get_parser_export(void);
void parser_cleanup_export(void);
Export* match(Export *export, InputForm *form, FILE* export_file,int flag, ParserBuffers *pbuffers);
int nexc_encode(InputForm *form,FILE* export_file, int struct_flag);
int infile_to_nexc_exp_append_bytes(Export *export, unsigned char *byte, size_t x, int control);
int infile_to_nexc_exp_append_string(Export *export,unsigned char *string, size_t x, int control);
Export* verify(Export *export,InputForm *form,FILE *export_file,ParserBuffers *pbuffers,size_t rowSize,int row,int flag);
bool terminal_to_nexc_match(InputForm *form, FILE* export_file,int struct_flag, char firstLetter, bool return_bool);
int matrix_parse(InputForm *form, FILE* in_file);
int row_parse (char key, Symbols *symbols);
int morpheme_index(const char *searchTerm, int *found_row, int *found_col);
const char *valuesSearch(const char *searchTerm);
#endif //PARSER_H