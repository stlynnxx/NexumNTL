//
// Created by steviexx on 10/25/26.
//
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "mainhelpers.h"

#include "main.h"
#include "Parser/parserhelpers.h"
#include "SourceGenerator/SourceGenerator.h"
// I should formalize this control variable at some point
FILE* file_handler(InputForm *form, int control) {
    switch (control) {
        case 0: {  // INPUT - Scan and open first matching .nexc file
            FileList files = {NULL, 0};
            DIR *dir = NULL;
            int found_any = 0;
            // Scan directory for .nexc files
            int scan_result = scan_directory("./Data/Export", ".nexc", &files);

            if (scan_result == -1) {
                fprintf(stderr, "[create_file] Failed to scan input directory\n");
                return NULL;
            }
            if (scan_result == 0) {
                fprintf(stderr, "[create_file] No .nexc files found in ./Data/Export\n");
                return NULL;
            }
            found_any = 1;
            // Try opening each candidate until one succeeds
            FILE *in_file = NULL;
            char filepath[PATH_MAX];
            for (int i = 0; i < files.count && in_file == NULL; i++) {
                snprintf(filepath, sizeof(filepath), "./Data/Export/%s",
                        files.entries[i]);
                in_file = fopen(filepath, "r");
                if (in_file == NULL) {
                    fprintf(stderr, "[create_file] Failed to open: %s\n", filepath);
                    // Continue to next candidate
                } else {
                    fprintf(stdout, "[create_file] Opened: %s\n", filepath);
                }
            }

            // Cleanup file list (but NOT the FILE*)
            free_file_list(&files);
            if (in_file == NULL) {
                fprintf(stderr, "[create_file] All candidate files failed to open\n");
                return NULL;
            }
            // Caller owns the returned FILE* - caller must fclose() it
            return in_file;
        }

        case 1:
            FILE *out_file = fopen(form->output_filename.data, "w+");
            return out_file;
            break;
        case 2:
            // INPUT - Scan and open first matching .nex file in /Matrix
            FileList files = {NULL, 0};
            DIR *dir = NULL;
            int found_any = 0;
            // Scan directory for .nexc files
            int scan_result = scan_directory("./Data/Matrix", ".nex", &files);

            if (scan_result == -1) {
                fprintf(stderr, "[create_file] Failed to scan input directory\n");
                return NULL;
            }
            if (scan_result == 0) {
                fprintf(stderr, "[create_file] No .nexc files found in ./Data/Export\n");
                return NULL;
            }
            found_any = 1;
            // Try opening each candidate until one succeeds
            FILE *in_file = NULL;
            char filepath[PATH_MAX];
            for (int i = 0; i < files.count && in_file == NULL; i++) {
                snprintf(filepath, sizeof(filepath), "./Data/Export/%s",
                        files.entries[i]);
                in_file = fopen(filepath, "r");
                if (in_file == NULL) {
                    fprintf(stderr, "[create_file] Failed to open: %s\n", filepath);
                    // Continue to next candidate
                } else {
                    fprintf(stdout, "[create_file] Opened: %s\n", filepath);
                }
            }

            // Cleanup file list (but NOT the FILE*)
            free_file_list(&files);
            if (in_file == NULL) {
                fprintf(stderr, "[create_file] All candidate files failed to open\n");
                return NULL;
            }
            // Caller owns the returned FILE* - caller must fclose() it
            return in_file;
        default:
            return NULL;
    }
}

int scan_directory(const char *dir_path, const char *extension, FileList *list)
{
    // Input validation
    if (dir_path == NULL || extension == NULL || list == NULL) {
        fprintf(stderr, "scan_directory: null argument\n");
        return -1;
    }

    // Prevents leaks if opendir() fails
    list->entries = NULL;
    list->count = 0;
    int capacity = 0;

    // OPEN DIRECTORY
    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        perror(dir_path);  // Shows the actual path that failed
        return -1;
    }

    // SCAN LOOP
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        // Skip . and ..
        if (entry->d_name[0] == '.') {
            if (entry->d_name[1] == '\0' || entry->d_name[1] == '.')
                continue;
        }

        // Extension filter
        size_t len = strlen(entry->d_name);
        size_t ext_len = strlen(extension);

        if (ext_len > 0 && len <= ext_len)
            continue;

        if (strcmp(entry->d_name + len - ext_len, extension) != 0)
            continue;

        // GROW ARRAY SAFELY
        if (list->count >= capacity) {
            int new_cap = (capacity == 0) ? 8 : capacity * 2;

            char **tmp = realloc(list->entries,
                                new_cap * sizeof(char *));
            if (tmp == NULL) {
                // CLEANUP ON FAILURE
                for (int i = 0; i < list->count; i++) {
                    free(list->entries[i]);
                }
                free(list->entries);
                closedir(dir);
                return -1;
            }

            list->entries = tmp;
            capacity = new_cap;
        }

        // COPY ENTRY NAME
        char *copy = strdup(entry->d_name);
        if (copy == NULL) {
            // CLEANUP ON FAILURE
            for (int i = 0; i < list->count; i++) {
                free(list->entries[i]);
            }
            free(list->entries);
            closedir(dir);
            return -1;
        }

        list->entries[list->count++] = copy;
    }

    // SUCCESS
    closedir(dir);
    return list->count;
}

void free_file_list(FileList *list)
{
    if (list == NULL || list->entries == NULL)
        return;

    for (int i = 0; i < list->count; i++) {
        free(list->entries[i]);
    }
    free(list->entries);

    list->entries = NULL;
    list->count = 0;
}
int set_filepath(InputForm *form, int source)

{
    const char *prefix;
    const char *name;
    size_t name_len;

    switch (source) {
        case OUTPUT_OPT:
            prefix   = "./Data/Export/";
            name     = form->output_filename.data;
            name_len = form->output_filename.length;
            break;

        case INPUT_OPT:
            prefix   = "./Data/Input_Files";
            name     = form->input_filename.data;
            name_len = form->input_filename.length;
            break;

        default:
            fprintf(stderr, "set_filepath: invalid source %d\n", source);
            return -1;
    }

    if (name == NULL) {
        fprintf(stderr, "set_filepath: filename is NULL\n");
        return -1;
    }

    const size_t prefix_len = strlen(prefix);

    if (prefix_len + name_len >= PATH_MAX) {
        fprintf(stderr, "set_filepath: path too long (%zu + %zu >= %d)\n",
                prefix_len, name_len, PATH_MAX);
    }

    char path[PATH_MAX];

    memcpy(path, prefix, prefix_len);
    memcpy(path + prefix_len, name, name_len);
    path[prefix_len + name_len] = '\0';
    switch (source) {
        case OUTPUT_OPT:
            in_append_string(form, path, prefix_len + name_len, 8);
            return 0;
            break;
        case INPUT_OPT:
            in_append_string(form, path, prefix_len + name_len, 9);
            return 0;
            break;
        default:
            return -1;
            break;
    }
}

//
static int get_filename(InputForm *form,int output, int opt) {
    int set_filepath_return;
    // NAME_MAX - 4 is to allow as much room as possible without stepping on the extension,
    // with the longest possible extension being .nexc
    static char unfinished_filename[NAME_MAX - 4];
    size_t unfinished_size;
    // +4 to get us back up to NAME_MAX
    static char finished_filename[sizeof(unfinished_filename) + 4];
    size_t finished_size = sizeof(finished_filename);
    size_t filepath_size;
    size_t filename_size;
    printf("Enter file name, without extension: ");
    scanf("%s", unfinished_filename);
    // filename_size = sizeof(unfinished_filename);
    char filepath[PATH_MAX + filename_size];
    const char *extension = (output == NEX) ? ".nex" : ".nexc";
    strcat(unfinished_filename, extension);
    unfinished_size = sizeof(unfinished_filename);
    strncat(finished_filename, unfinished_filename, finished_size);
    finished_filename[sizeof(finished_filename) - 1] = '\0';
    // sets output filename in form as finished_filename
    in_append_string(form, finished_filename, sizeof(finished_filename) - 1, opt);
    set_filepath_return = set_filepath(form, opt);
    if (set_filepath_return == 0) {
        return 0;
    }
    if (set_filepath_return != 0) {
        return -1;
    }

}
static int read_choice(const char *prompt, int lo, int hi) {
    int value;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= lo && value <= hi) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
            return value;
        }
        fprintf(stderr, "Invalid input — enter %d or %d.\n", lo, hi);
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}


void in_file_to_nexc_cleanup(FILE* in_file, Export *export_form, InputForm *form) {
    // in_file cleanup
    fclose(in_file);
    // form cleanup
    input_free(form);
    // export_form cleanup
    export_form_free(export_form);

}
EngramStore *engram_trie_get_store(EngramTrie *trie,const char *store_id) {
    int strcmprtn;
    for (size_t i = 0; i < trie->count; i++) {
        EngramStore *store = trie->stores[i];

        strcmprtn = strcmp(store->store_id.data, store_id);

        if (strcmprtn == 0) {
            return store;
        }
    }
    return NULL;
}

int engram_trie_add_store(EngramTrie *trie, EngramStore *store) {
    if (trie == NULL || store == NULL) {
        return -1;
    }
    if (trie->count >= trie->capacity) {
        if (trie->capacity > SIZE_MAX / 2 / sizeof(EngramStore *)) {
            return -1;
        }
        size_t new_capacity = trie->capacity * 2;
        EngramStore **temp = realloc(trie->stores,new_capacity * sizeof(EngramStore *));
        if (temp == NULL) {
            return -1;
        }
        trie->stores = temp;
        trie->capacity = new_capacity;
    }
    trie->stores[trie->count] = store;
    trie->count++;
    return 0;
}

EngramTrie *engram_trie_init(void) {
    EngramTrie *engram_trie = calloc(1, sizeof(*engram_trie));
    if (engram_trie == NULL) {
        return NULL;
    }
    engram_trie->capacity = 10;
    engram_trie->count = 0;
    engram_trie->stores = calloc(engram_trie->capacity,sizeof(EngramStore *));
    if (engram_trie->stores == NULL) {
        free(engram_trie);
        return NULL;
    }
    return engram_trie;
}
EngramStore *engram_store_init(unsigned int store_number) {
    EngramStore *store = calloc(1, sizeof *store);
    if (store == NULL) {
        return NULL;
    }
    store->capacity = 1000;
    store->branch_number = 1;
    store->engrams = calloc(
        store->capacity,
        sizeof *store->engrams
    );
    if (store->engrams == NULL) {
        free(store);
        return NULL;
    }
    store->store_id.capacity = 50;
    store->store_id.length = 0;
    store->store_id.data = calloc(
        store->store_id.capacity,
        sizeof(char)
    );

    if (store->store_id.data == NULL) {
        free(store->engrams);
        free(store);
        return NULL;
    }
    int result = snprintf(
    store->store_id.data,
    store->store_id.capacity,
    "S%02u", store_number);

    if (result < 0 ||
    (size_t)result >= store->store_id.capacity) {
        free(store->store_id.data);
        free(store->engrams);
        free(store);
        return NULL;
    }

    store->store_id.length = (size_t)result;
    store->memkey_store.length =  0;
    store->memkey_store.capacity = 16;
    store->memkey_store.data = malloc(16);
    store->association_store.length = 0;
    store->association_store.capacity = 16;
    store->association_store.data = malloc(16);
    return store;
}
Engram *engram_create(EngramStore *store) {
    if (store == NULL ||
        store->engrams == NULL ||
        store->count >= store->capacity) {
        return NULL;
        }

    size_t index = store->count;
    Engram *engram = &store->engrams[index];

    *engram = (Engram){0};

    store->count++;

    return engram;
}

Engram *engram_get(EngramStore *store, EngramID id) {
    if (store == NULL || id == 0 || id > store->count) {
        return NULL;
    }

    return &store->engrams[id - 1];
}

void engram_store_free(EngramStore *store) {
    if (store == NULL) {
        return;
    }

    free(store->engrams);
    free(store->memkey_store.data);
    free(store->association_store.data);
    free(store);
}


void engram_append(const char *string, Engram *engram, int engram_append_flag) {
    if (string == NULL || engram == NULL) {
        fprintf(stderr, "engram_append: NULL argument\n");
        return;
    }

    switch (engram_append_flag) {
        case Engram_Memkey: {
            DynamicBuffers *buffer = &engram->key.key;

            size_t length = strlen(string);

            if (length > SIZE_MAX - buffer->length - 1) {
                fprintf(stderr, "engram_append: size overflow\n");
                return;
            }

            size_t new_length = buffer->length + length;
            size_t new_capacity = new_length + 1;

            char *data = realloc(buffer->data, new_capacity);

            if (data == NULL) {
                perror("realloc error");
                return;
            }

            memcpy(data + buffer->length, string, length + 1);

            buffer->data = data;
            buffer->length = new_length;
            buffer->capacity = new_capacity;
            break;
        }

        case Engram_Association: {
            if (engram->key.associationBank == NULL) {
                engram->key.associationBank =
                    calloc(1, sizeof *engram->key.associationBank);

                if (engram->key.associationBank == NULL) {
                    perror("calloc error");
                    return;
                }
            }

            DynamicBuffers *buffer =
                &engram->key.associationBank->associations;

            size_t length = strlen(string);

            if (length > SIZE_MAX - buffer->length - 1) {
                fprintf(stderr, "engram_append: size overflow\n");
                return;
            }

            size_t new_length = buffer->length + length;
            size_t new_capacity = new_length + 1;

            char *data = realloc(buffer->data, new_capacity);

            if (data == NULL) {
                perror("realloc error");
                return;
            }

            memcpy(data + buffer->length, string, length + 1);

            buffer->data = data;
            buffer->length = new_length;
            buffer->capacity = new_capacity;
            break;
        }

        case Engram_Associator: {
            // Still need to establish the destination
            // within the Associator structure.
            fprintf(stderr, "engram_append: associator not implemented\n");
            return;
        }

        default:
            fprintf(stderr, "engram_append: invalid flag\n");
            return;
    }
}
static int checked_size_add(size_t *total, size_t amount) {
    if (total == NULL) {
        return -1;
    }
    if (amount > SIZE_MAX - *total) {
        return -1;
    }
    total += amount;
    return 0;
}


size_t engram_trie_export_size(const EngramTrie *trie) {
    if (trie == NULL) {
        return 0;
    }
    size_t total_size = sizeof(EngramExportHeader);
    // store level
    for (size_t i = 0; i < trie->count; i++) {
        EngramStore *store = trie->stores[i];
        total_size += sizeof(EngramExportStore);
        total_size += store->store_id.length + 1;

        // engram level
        for (size_t j = 0; j < store->count; j++) {
            Engram *engram = &store->engrams[j];
            if (checked_size_add(&total_size, sizeof(EngramExportRecord)) != 0) {
                return 0;
            }
            if (checked_size_add(&total_size, engram->id.length) != 0 || checked_size_add(&total_size, 1) != 0) {
                return 0;
            }
            total_size += engram->key.key.length + 1;

            if (engram->associationBank != NULL && engram->associationBank->associationBank != NULL) {
                total_size += engram->associationBank->associationBank->associations.length + 1;
            }

            if (engram->associator != NULL) {
                total_size += engram->associator->key.key.length + 1;

                if (engram->associator->associationBank != NULL &&
                    engram->associator->associationBank->associationBank != NULL) {

                    total_size += engram->associator->associationBank
                                        ->associationBank->associations.length + 1;
                    }
            }

        }

    }
    return total_size;
}

int trie_traverse(EngramTrie *trie, const char *store_id) {
    if (trie == NULL) {
        return -1;
    }
    if (store_id == NULL) {
        return -1;
    }

    EngramStore *store = engram_trie_get_store(trie, store_id);
    if (store == NULL) {
        return -1;
    }

    return 0;
}

void main_general_cleanup();
