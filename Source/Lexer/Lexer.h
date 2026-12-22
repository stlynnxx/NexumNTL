//
// Created by steviexx on 2/28/26.
//

#ifndef LEXER_H
#define LEXER_H

#include "../SymbolTable/SymbolTable.h"
#include "../SourceGenerator/SourceGenerator.h"
#include <stddef.h>

typedef struct {
    DynamicBuffers mainArray;
    // We may end up coming back in here and creating a second array to handle nexcode passes
} MemoryFileLoad;

void lexer_run_interface(InputForm *form, int intype);



#endif //NEXUMNTL_LEXER_H