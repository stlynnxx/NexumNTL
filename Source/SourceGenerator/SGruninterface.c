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
    if (!form || !export_file || (output != NEX && output != NEXC)) return -1;
    if (in_type == TERMINAL_IN) return terminal_inp(export_file, form, output);
    if (in_type == FILE_IN && output == NEX) return usrmor_input(export_file, form) < 0 ? -1 : 0;
    if (in_type == FILE_IN && output == NEXC && parser_check) {
        Export *exp = get_parser_export();
        return nexc(export_file, form, exp) < 0 ? -1 : 0;
    }
    fprintf(stderr, "Source generator input route is not implemented.\n");
    return -1;
}
//
int send_to_generator(Export *exp, FILE* export_file) {
    if (!exp || !export_file) return -1;
    return format_from_export(export_file, exp, exp->assocCount, 0) < 0 ? -1 : 0;
}

int sgRun(InputForm *form,FILE* export_file,int nexcodeFlag, bool pCheck, int sourceFlag) {
    return sg_routing(form, export_file, nexcodeFlag, sourceFlag, pCheck);
}