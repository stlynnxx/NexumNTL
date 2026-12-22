//
// Created by steviexx on 9/26/26.
//

#ifndef NEXUMNTL_SGHELPERS_H
#define NEXUMNTL_SGHELPERS_H
#include "SourceGenerator.h"
#include "SourceGenerator.h"
#include "SourceGenerator.h"


int input_free(InputForm* form);
InputForm* input_init();
int in_ensure_capacity(InputForm *form, size_t extra, int control);
int in_append_bytes(InputForm *form, const char *byte, size_t x, int control);
int in_append_string(InputForm *form, const char *string, size_t x, int control);
int unsigned_char_in_append_string(InputForm  *form, unsigned char *encodedString, size_t x, int control);
int in_append_char(InputForm *form, char c, int control);
void SG_line_parse(InputForm *form);


#endif //NEXUMNTL_SGHELPERS_H
