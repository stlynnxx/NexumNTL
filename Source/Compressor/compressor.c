//
// Created by steviexx on 9/16/26.
//

#include "compressor.h"
#include <ctype.h>
#include "../Parser/Parser.h"
#include "../Parser/parserhelpers.h"
#include "../Usrmor/usermorpheme.h"
#include "../SourceGenerator/SGhelpers.h"
#include "../mainhelpers.h"
#include "../main.h"


void input_collect(InputForm *input) {
    (void)input;
    // this will need to get the input from python, get it translated into nexcode from NTL,
    // and then append it into the input buff
}

// FILE *inFile = fopen("../Data/usrmor_upload/", "r");
Unencoded *unc_exp = NULL;
Unencoded* unc_export(void) {
    return unc_exp;
}

void compressor_collect(InputForm *form,int intype, int output) {
    if (!form) return;
    if (intype == 0 && output == NEXC) {
        // Use the same checked, staged file path as the agent.
        if (run(AGENT_OPT, NULL, NULL, AGENT_FILE, output, NULL, 0, NULL))
            fprintf(stderr, "Compression failed.\n");
    } else if (intype == 1) {
        printf("Enter term: ");
        char *line = NULL;
        size_t cap = 0;
        if (getline(&line, &cap, stdin) >= 0) {
            line[strcspn(line, "\r\n")] = '\0';
            form->terminal_input.length = 0;
            if (!in_append_string(form, line, strlen(line), terminal_input)) {
                Unencoded *unencoded = unencoded_init();
                if (unencoded && !comp_append_bytes(unencoded, form) &&
                    !usrmor_match(form, NULL, NULL, NULL, unencoded, line[0], true, 0)) {
                    unencoded_free(unc_exp);
                    unc_exp = unencoded;
                } else unencoded_free(unencoded);
            }
        }
        free(line);
    } else {
        fprintf(stderr, "Compression route is not implemented.\n");
    }
}