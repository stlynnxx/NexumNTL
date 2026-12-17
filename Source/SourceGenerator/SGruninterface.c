//
// Created by steviexx on 9/25/26.
//

#include "SGruninterface.h"
#include "SGhelpers.h"
#include "../main.h"

//
int sg_routing(InputForm *form, FILE *export_file, int output,
               int in_type, int parser_check)
{
    int usr_return;
    int term_return;

    if (export_file == NULL)
        return 1;

    // output: 0 = nex, 1 = nexc
    // in_type: 0 = terminal, 1 = inFile

    if (output == 0) {
        // Handling .nex
        switch (in_type) {
            case 0:
                // form is freed by terminal_inp()
                term_return = terminal_inp(export_file, form, output);

                if (term_return == -1) {
                    printf("terminal input failure");
                    exit(EXIT_FAILURE);
                }
                else {
                    printf("Success!");
                }
                break;

            case 1:
                // form is freed by usrmor_input()
                usr_return = usrmor_input(export_file, form);

                if (usr_return == -1) {
                    perror("sgrun failure");
                    exit(EXIT_FAILURE);
                }
                else {
                    printf("SG run success!");
                }
                break;

            case 2:
                break;

            default:
                break;
        }
    }
    else if (output == 1) {
        // Handling .nexc
        switch (in_type) {
            case 0:
                // form is freed by terminal_inp()
                term_return = terminal_inp(export_file, form, output);

                if (term_return == -1) {
                    printf("terminal input failure");
                    exit(EXIT_FAILURE);
                }
                break;

            case 1:
                // Input coming from usermorpheme
                if (parser_check == 0) {
                    // form is freed by usrmor_input()
                    usr_return = usrmor_input(export_file, form);

                    if (usr_return == -1) {
                        perror("sgrun failure");
                        exit(EXIT_FAILURE);
                    }
                    else {
                        printf("SG run success!");
                    }
                }
                else if (parser_check == 1) {
                    // Parser-specific input logic goes here.
                }
                break;

            default:
                break;
        }

        if (parser_check) {
            Export *exp = get_parser_export();
            nexc(export_file, form, exp);
        }
    }
    else {
        printf("Invalid output type.\n");
        fclose(export_file);
        return 1;
    }

    fclose(export_file);
    return 0;
}
//
void send_to_generator(Export *exp, FILE* export_file) {
    format_from_export(export_file,exp, exp->assocCount, 0);

}

void sgRun(InputForm *form,FILE* export_file,int nexcodeFlag, bool pCheck, int sourceFlag) {
    sg_routing(form, export_file,nexcodeFlag, sourceFlag, pCheck);
}