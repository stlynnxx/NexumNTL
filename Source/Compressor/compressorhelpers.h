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

inline EngramStore *vocab_file_parse(FILE *vocab_file,unsigned int store_number);
inline int vocab_append_bytes(VocabForm *vocab_form,const void *bytes,size_t length,int control_flag);
inline int vocab_append_string(VocabForm *vocab_form, char *string, int control_flag);
inline int explore_dir(const char* dir_path, const char* extension, char*** results, int* count);
inline InputForm* in_init();
inline int comp_append_bytes(Unencoded *unencoded, InputForm *in);
inline int comp_from_file_append_bytes(InputForm *form,ParserBuffers *pbuffers, FILE* in_file, FILE* export_file,int output);
inline long get_file_size(FILE *in_file);
inline FILE* init_export(InputForm *form);
inline void line_parse(Export *export,ParserBuffers *pbuffers, InputForm *form, FILE* export_file);
#endif //NEXUMNTL_COMPRESSORHELPERS_H
