//
// Created by steviexx on 9/19/26.
//

#include "usermorpheme.h"

#include "usrmorhelpers.h"
#include "../SymbolTable/SymbolTable.h"
#include "../Parser/Parser.h"
#include "../SourceGenerator/SourceGenerator.h"
#include "../SourceGenerator/SGruninterface.h"
#define USRMOR_PATH "../Data/usrmor.nex"
#define TERMINAL_SOURCE_FLAG 0
#define FILE_SOURCE_FLAG 1

//
int usrmor_commit(InputForm *form, Export *export, FILE* export_file, ParserBuffers *pbuffers, int row, int row_size,int flag) {
    return verify(export, form, export_file, pbuffers, (size_t)row_size, row, flag) ? 0 : -1;
}

//
int usrmor_match(InputForm *form, Export *export_form, FILE *export_file, ParserBuffers *pbuffers, Unencoded *unencoded, char first_letter, bool pCheck, int flag) {
    if (!unencoded || !unencoded->morpheme.data || !unencoded->morpheme.length ||
        toupper((unsigned char)first_letter) != toupper((unsigned char)unencoded->morpheme.data[0]))
        return -1;
    int found_i, row;
    if (morpheme_index(unencoded->morpheme.data, &row, &found_i) != 0) return -1;
    if (form) {
        form->found_i = found_i;
        form->found_row = row;
    }
    if (!pCheck && export_form && pbuffers) {
        int row_size = valuesMatrix.row[row].count;
        return usrmor_commit(form, export_form, export_file, pbuffers, row, row_size, flag);
    }
    return 0;
}

//

bool terminal_to_nexc_usrmor_add_p(
    InputForm *form, Export *export_form, FILE *export_file, int foundI, bool add_p_check)
{
    (void)foundI;
    (void)add_p_check;
    if (!form) return false;
    Unencoded *unencoded = unencoded_init();
    if (!unencoded) return false;
    int result = terminalToNexcUsrAppendString(unencoded, form);
    if (!result && unencoded->morpheme.length)
        result = usrmor_match(form, export_form, export_file, NULL, unencoded,
                              unencoded->morpheme.data[0], true, 0);
    else result = -1;
    unencoded_free(unencoded);
    return result == 0;
}

//
int usrmor_add_p(InputForm *form,Export *export,FILE *export_file,ParserBuffers *pbuffers,char *byte,int foundI,int flag)
{
    if (!byte || !pbuffers || !pbuffers->Buffers.length) return -1;
    Unencoded *unencoded = unencoded_init();
    if (!unencoded) return -1;
    int result = usr_append_string(unencoded, byte, foundI, pbuffers->Buffers.length);
    if (!result)
        result = usrmor_match(form, export, export_file, pbuffers, unencoded,
                              unencoded->morpheme.data[0], false, flag);
    unencoded_free(unencoded);
    return result;
}

void usrmor_add(char *byte, int foundI) {
    (void)foundI;
    int r, c;
    if (morpheme_index(byte, &r, &c)) fprintf(stderr, "User morpheme insertion failed.\n");
}
