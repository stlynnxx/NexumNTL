//
// Created by steviexx on 9/24/26.
//

#ifndef NEXUMNTL_USRMORHELPERS_H
#define NEXUMNTL_USRMORHELPERS_H
#include "../Parser/Parser.h"
#include "../SymbolTable/SymbolTable.h"
#include "usermorpheme.h"

int usr_ensure_capacity(Unencoded *unencoded, size_t extra);
int usr_append_bytes(Unencoded *unencoded, const void *form, size_t x);
int usr_append_string(Unencoded *unencoded, char *byte, int foundI, size_t x);
int usr_append_char(Unencoded *unencoded, char c);
int unencoded_free(Unencoded* unencoded);
Unencoded* unencoded_init();
int terminalToNexcUsrAppendString(Unencoded *unencoded, InputForm *form);


#endif //NEXUMNTL_USRMORHELPERS_H
