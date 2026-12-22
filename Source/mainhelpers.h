//
// Created by steviexx on 10/25/26.
//

#ifndef NEXUMNTL_MAINHELPERS_H
#define NEXUMNTL_MAINHELPERS_H
#include "SourceGenerator/SourceGenerator.h"

typedef struct {
    char **entries;
    int count;
} FileList;

typedef enum {
    Engram_Memkey = 0,
    Engram_Associator = 1,
    Engram_Association = 2,
    Engram_memkeyID = 3,
    Engram_associatorID = 4,
    Engram_associationID = 5
} EngramAppendFlag;

Engram* engram_helpers(EngramStore *store);
int engram_append(const char *string, Engram *engram, int engram_append_flag);
Engram *engram_create(EngramStore *store);
Engram *engram_get(EngramStore *store, EngramID id);
void engram_store_free(EngramStore *store);
EngramStore *engram_store_init(unsigned int store_number);
EngramTrie *engram_trie_init(void);
void engram_trie_free(EngramTrie *trie);
size_t engram_trie_export_size(const EngramTrie *trie);
int engram_trie_export(const EngramTrie *trie, char *output, size_t output_capacity);
EngramStore *engram_trie_get_store(EngramTrie *trie, const char *store_id);
int engram_trie_add_store(EngramTrie *trie, EngramStore *store);
int trie_traverse(EngramTrie *trie, const char *store_id);
int scan_directory(const char *dir_path, const char *extension, FileList *list);
void free_file_list(FileList *list);
int get_filename(InputForm *form,int output, int opt);
int read_choice(const char *prompt, int lo, int hi);
int set_filepath(InputForm *form, int source);
FILE* file_handler(InputForm *form, int control);
int in_file_to_nexc_cleanup(FILE *in_file,Export *export_form,InputForm *form);
void main_general_cleanup(void);
#endif //NEXUMNTL_MAINHELPERS_H
