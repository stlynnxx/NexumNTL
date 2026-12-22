//
// Created by steviexx on 2/28/26.
//

#ifndef MAIN_H
#define MAIN_H

#include <stddef.h>
#ifndef VOCAB_DIR
#define VOCAB_DIR "~/CLionProjects/NexumNTL-C/Vocab/nex"
#endif

// replacement for nex_code_flag
typedef enum {
    AGENT_OPT = 0,
    HUMAN_OPT = 1,
    RAW_MORP = 2,
    MATRIX_OPT = 3,
    AGENT_FILE = 4,
    ENGRAM_CREATE = 5,
    OUTPUT_OPT = 6,
    INPUT_OPT = 7,
} Options;

typedef enum {
    NEX = 0,
    NEXC = 1
} OutType;

extern OutType outType;
typedef enum {
    TERMINAL_IN = 0,
    FILE_IN = 1,
    AGENT = 2
} InType;

int run(int agency_opt, const char *morpheme, int *encoded_value, int agent_morpheme_opt, int agent_output_opt, char *output, size_t output_capacity, char vocab_file_name[256]);

void main_general_cleanup(void);

#endif //MAIN_H