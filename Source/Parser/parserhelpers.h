//
// Created by steviexx on 10/1/26.
//

#ifndef NEXUMNTL_PHELPERS_H
#define NEXUMNTL_PHELPERS_H

#include "Parser.h"


int builder_append_string(Builder *builderr, char *string, size_t x, int control);
int builder_append_char(Builder *builderr, char c, int control);
int builder_append_bytes(Builder *builderr, char *byte, size_t x, int control);
Builder* build_init();
ParserBuffers* pbuffers_init();
Export* export_form_init();
int export_form_free(Export *export);
int builder_free(Builder *builder);
int pbuff_free(ParserBuffers *pbuffers);
int pbuff_append_bytes(ParserBuffers *pbuffers, char *byte, size_t x, int control);
int export_form_ensure_capacity(Export *export, size_t extra, int control);
int pbuff_append_string(ParserBuffers *pbuffers, char *string, size_t x, int control);
int pbuff_append_char(ParserBuffers *pbuffers, char c, int control);
int infile_to_nexc_exp_append_bytes(Export *export, unsigned char *byte, size_t x, int control);



#endif //NEXUMNTL_PHELPERS_H
