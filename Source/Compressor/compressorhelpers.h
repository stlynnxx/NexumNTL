//
// Created by steviexx on 9/27/26.
//
#ifndef NEXUMNTL_COMPRESSORHELPERS_H
#define NEXUMNTL_COMPRESSORHELPERS_H

#include "compressor.h"
#include <ctype.h>
#include "../Parser/Parser.h"
#include "../Usrmor/usermorpheme.h"

typedef struct {

    DynamicBuffers parent_morpheme;
    DynamicBuffers associator;
    DynamicBuffers association;
    DynamicBuffers memkey_ID;
    DynamicBuffers associator_ID;
    DynamicBuffers association_ID;

} VocabForm;


int comp_from_file_append_bytes(InputForm *form,ParserBuffers *pbuffers, FILE* in_file, FILE* export_file,int output);
EngramStore *vocab_file_parse(FILE *vocab_file,unsigned int store_number);
EngramStore *vocab_file_parse_mode(FILE *vocab_file,unsigned int store_number, bool encoded);
int buffer_append(DynamicBuffers *buffer, const char *data, size_t length);
int vocab_append_bytes(VocabForm *vocab_form,const void *bytes,size_t length,int control_flag);
int vocab_append_string(VocabForm *vocab_form, const char *string, int control_flag);
int explore_dir(const char* dir_path, const char* extension, char*** results, int* count);
InputForm* in_init();
int comp_append_bytes(Unencoded *unencoded, InputForm *in);
long get_file_size(FILE *in_file);
FILE* init_export(InputForm *form);
int line_parse(Export *export,ParserBuffers *pbuffers, InputForm *form, FILE* export_file);
int line_parse_mode(Export *export, ParserBuffers *pbuffers, InputForm *form, FILE *export_file, bool encoded);
#endif //NEXUMNTL_COMPRESSORHELPERS_H
