//
// Created by steviexx on 10/25/26.
//
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include <ctype.h>
#include "Compressor/compressorhelpers.h"
#include "SourceGenerator/SGhelpers.h"
#include "mainhelpers.h"

#include "main.h"
#include "Parser/parserhelpers.h"
#include "SourceGenerator/SourceGenerator.h"
// I should formalize this control variable at some point
FILE* file_handler(InputForm *form, int control)
{
    if (!form) return NULL;
    switch (control) {
        case 0:
            if (!form->input_filepath.length) return NULL;
            return fopen(form->input_filepath.data, "r");
        case 1:
            if (!form->output_filepath.length) return NULL;
            return fopen(form->output_filepath.data, "w");
        case 2: {
            FileList files = {NULL, 0};
            if (scan_directory("./Data/Matrix", ".nex", &files) <= 0) {
                free_file_list(&files);
                return NULL;
            }
            FILE *in_file = NULL;
            for (int i = 0; i < files.count && !in_file; i++) {
                char filepath[PATH_MAX];
                int n = snprintf(filepath, sizeof(filepath), "./Data/Matrix/%s", files.entries[i]);
                if (n < 0 || (size_t)n >= sizeof(filepath)) continue;
                in_file = fopen(filepath, "r");
            }
            free_file_list(&files);
            return in_file;
        }
        default:
            fprintf(stderr, "[file_handler] Invalid control: %d\n", control);
            return NULL;
    }
}


int scan_directory(const char *dir_path, const char *extension, FileList *list)
{
    if (dir_path == NULL || extension == NULL || list == NULL) {
        fprintf(stderr, "scan_directory: null argument\n");
        return -1;
    }

    list->entries = NULL;
    list->count = 0;

    size_t capacity = 0;

    DIR *dir = opendir(dir_path);

    if (dir == NULL) {
        perror(dir_path);
        return -1;
    }

    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {

        // Skip . and ..
        if (entry->d_name[0] == '.') {
            if (entry->d_name[1] == '\0' ||
                (entry->d_name[1] == '.' &&
                 entry->d_name[2] == '\0')) {
                continue;
            }
        }

        // Extension filter
        size_t len = strlen(entry->d_name);
        size_t ext_len = strlen(extension);

        if (ext_len == 0 || len <= ext_len)
            continue;

        if (strcmp(entry->d_name + len - ext_len, extension) != 0)
            continue;

        // Grow array
        if ((size_t)list->count >= capacity) {

            size_t new_cap = (capacity == 0) ? 8 : capacity * 2;

            if (new_cap < capacity ||
                new_cap > SIZE_MAX / sizeof(char *)) {
                goto cleanup_failure;
            }

            char **tmp = realloc(
                list->entries,
                new_cap * sizeof(char *)
            );

            if (tmp == NULL)
                goto cleanup_failure;

            list->entries = tmp;
            capacity = new_cap;
        }

        // Copy entry name
        char *copy = strdup(entry->d_name);

        if (copy == NULL)
            goto cleanup_failure;

        if (list->count == INT_MAX) { free(copy); goto cleanup_failure; }
        list->entries[list->count++] = copy;
    }

    if (closedir(dir) == -1) {
        perror("scan_directory: closedir");
        goto list_cleanup_failure;
    }

    return list->count;

cleanup_failure:
    closedir(dir);

list_cleanup_failure:
    for (int i = 0; i < list->count; i++) {
        free(list->entries[i]);
    }

    free(list->entries);
    list->entries = NULL;
    list->count = 0;

    return -1;
}

//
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

    if (!form) return -1;
    switch (source) {
        case OUTPUT_OPT:
            prefix   = "./Data/Export/";
            name     = form->output_filename.data;
            name_len = form->output_filename.length;
            break;

        case INPUT_OPT:
            prefix   = "./Data/Input_Files/";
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

    if (prefix_len >= PATH_MAX || name_len >= PATH_MAX - prefix_len) {
        fprintf(stderr, "set_filepath: path too long (%zu + %zu >= %d)\n",
                prefix_len, name_len, PATH_MAX);
        return -1;
    }

    char path[PATH_MAX];

    memcpy(path, prefix, prefix_len);
    memcpy(path + prefix_len, name, name_len);
    path[prefix_len + name_len] = '\0';
    if (!form) return -1;
    switch (source) {
        case OUTPUT_OPT:
            form->output_filepath.length = 0;
            return in_append_string(form, path, prefix_len + name_len, output_filepath);
            break;
        case INPUT_OPT:
            form->input_filepath.length = 0;
            return in_append_string(form, path, prefix_len + name_len, input_filepath);
            break;
        default:
            return -1;
            break;
    }
}

//
int get_filename(InputForm *form,int output, int opt) {
    if (!form || (output != NEX && output != NEXC) ||
        (opt != INPUT_OPT && opt != OUTPUT_OPT)) return -1;
    char unfinished_filename[NAME_MAX + 2];
    char finished_filename[NAME_MAX + 1];
    printf("Enter file name, without extension: ");
    fflush(stdout);
    if (!fgets(unfinished_filename, sizeof(unfinished_filename), stdin)) return -1;
    size_t length = strcspn(unfinished_filename, "\r\n");
    if (unfinished_filename[length] == '\0' && !feof(stdin)) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        return -1;
    }
    unfinished_filename[length] = '\0';
    if (!length || strchr(unfinished_filename, '/') || strchr(unfinished_filename, '\\') ||
        strcmp(unfinished_filename, ".") == 0 || strcmp(unfinished_filename, "..") == 0) return -1;
    const char *extension = opt == INPUT_OPT || output == NEX ? ".nex" : ".nexc";
    int n = snprintf(finished_filename, sizeof(finished_filename), "%s%s", unfinished_filename, extension);
    if (n < 0 || (size_t)n >= sizeof(finished_filename)) return -1;
    // Options and StructFlags are distinct enums.
    int field = opt == OUTPUT_OPT ? output_filename : input_filename;
    if (opt == OUTPUT_OPT) form->output_filename.length = 0;
    else form->input_filename.length = 0;
    if (in_append_string(form, finished_filename, (size_t)n, field)) return -1;
    return set_filepath(form, opt);
}

//
int read_choice(const char *prompt, int lo, int hi)
{
    char *line = NULL;
    size_t capacity = 0;
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (getline(&line, &capacity, stdin) < 0) { free(line); return -1; }
        char *end;
        errno = 0;
        long value = strtol(line, &end, 10);
        if (end != line) {
            while (isspace((unsigned char)*end)) end++;
            if (!errno && !*end && value >= lo && value <= hi) {
                free(line);
                return (int)value;
            }
        }
        fprintf(stderr, "Invalid input — enter a value from %d to %d.\n", lo, hi);
    }
}
//
int in_file_to_nexc_cleanup(FILE *in_file,Export *export_form,InputForm *form)
{
    int result = 0;

    if (in_file != NULL && fclose(in_file) == EOF) {
        result = -1;
    }

    if (form != NULL && input_free(form) != 0) {
        result = -1;
    }

    if (export_form != NULL && export_form_free(export_form) != 0) {
        result = -1;
    }

    return result;
}

EngramStore *engram_trie_get_store(EngramTrie *trie,const char *store_id) {
    if (!trie || !store_id) return NULL;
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
    if (!trie || !store || !store->store_id.data || trie->count > trie->capacity ||
        (trie->capacity && !trie->stores)) return -1;
    for (size_t i = 0; i < trie->count; i++) {
        if (trie->stores[i] == store ||
            (trie->stores[i] && trie->stores[i]->store_id.data &&
             strcmp(trie->stores[i]->store_id.data, store->store_id.data) == 0)) return -1;
    }
    if (trie->count >= trie->capacity) {
        if (trie->capacity > SIZE_MAX / 2 / sizeof(EngramStore *)) {
            return -1;
        }
        size_t new_capacity = trie->capacity ? trie->capacity * 2 : 10;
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
    store->memkey_store.data = calloc(16, 1);
    store->association_store.length = 0;
    store->association_store.capacity = 16;
    store->association_store.data = calloc(16, 1);
    if (!store->memkey_store.data || !store->association_store.data) {
        engram_store_free(store);
        return NULL;
    }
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
    if (!store || !id.data || !id.length) return NULL;
    for (size_t i = 0; i < store->count; i++) {
        Engram *engram = &store->engrams[i];
        if (engram->id.length == id.length && engram->id.data &&
            memcmp(engram->id.data, id.data, id.length) == 0) return engram;
    }
    return NULL;
}

void engram_store_free(EngramStore *store) {
    if (!store) return;
    for (size_t i = 0; i < store->count; i++) {
        Engram *e = &store->engrams[i];
        free(e->id.data);
        free(e->key.key.data);
        if (e->key.associationBank) {
            free(e->key.associationBank->associations.data);
            free(e->key.associationBank);
        }
        if (e->associator) {
            free(e->associator->key.key.data);
            if (e->associator->key.associationBank) {
                free(e->associator->key.associationBank->associations.data);
                free(e->associator->key.associationBank);
            }
            free(e->associator);
        }
    }
    free(store->engrams);
    free(store->store_id.data);
    free(store->memkey_store.data);
    free(store->association_store.data);
    free(store);
}

void engram_trie_free(EngramTrie *trie) {
    if (!trie) return;
    for (size_t i = 0; i < trie->count; i++) engram_store_free(trie->stores[i]);
    free(trie->stores);
    free(trie);
}


int engram_append(const char *string, Engram *engram, int engram_append_flag) {
    if (!string || !engram) return -1;
    switch (engram_append_flag) {
        case Engram_Memkey:
            return buffer_append(&engram->key.key, string, strlen(string));
        case Engram_Association:
            if (!engram->key.associationBank) {
                engram->key.associationBank = calloc(1, sizeof *engram->key.associationBank);
                if (!engram->key.associationBank) return -1;
            }
            return buffer_append(&engram->key.associationBank->associations, string, strlen(string));
        case Engram_Associator:
            if (!*string) return 0;
            if (!engram->associator) {
                engram->associator = calloc(1, sizeof *engram->associator);
                if (!engram->associator) return -1;
            }
            return buffer_append(&engram->associator->key.key, string, strlen(string));
        default:
            return -1;
    }
}
static int checked_size_add(size_t *total, size_t amount) {
    if (total == NULL) {
        return -1;
    }
    if (amount > SIZE_MAX - *total) {
        return -1;
    }
    *total += amount;
    return 0;
}


size_t engram_trie_export_size(const EngramTrie *trie) {
    if (!trie || trie->count > trie->capacity || (trie->count && !trie->stores)) return 0;
    size_t total_size = sizeof(EngramExportHeader);
    for (size_t i = 0; i < trie->count; i++) {
        EngramStore *store = trie->stores[i];
        if (!store || store->count > store->capacity || (store->count && !store->engrams) ||
            checked_size_add(&total_size, sizeof(EngramExportStore)) ||
            checked_size_add(&total_size, store->store_id.length) ||
            checked_size_add(&total_size, 1)) return 0;
        for (size_t j = 0; j < store->count; j++) {
            Engram *engram = &store->engrams[j];
            if (checked_size_add(&total_size, sizeof(EngramExportRecord)) ||
                checked_size_add(&total_size, engram->id.length) ||
                checked_size_add(&total_size, 1) ||
                checked_size_add(&total_size, engram->key.key.length) ||
                checked_size_add(&total_size, 1)) return 0;
            if (engram->key.associationBank &&
                (checked_size_add(&total_size, engram->key.associationBank->associations.length) ||
                 checked_size_add(&total_size, 1))) return 0;
            if (engram->associator) {
                if (checked_size_add(&total_size, engram->associator->key.key.length) ||
                    checked_size_add(&total_size, 1)) return 0;
                if (engram->associator->key.associationBank &&
                    (checked_size_add(&total_size, engram->associator->key.associationBank->associations.length) ||
                     checked_size_add(&total_size, 1))) return 0;
            }
        }
    }
    return total_size;
}

/* Write a string into the already-sized string area. Offsets are relative to
 * the beginning of the output buffer; length excludes the NUL terminator. */
static int export_string(char *output, size_t total, size_t *cursor,
                         const DynamicBuffers *source, EngramExportString *dest)
{
    if (!source) return 0; // absent optional bank
    if (*cursor >= total || source->length > total - *cursor - 1 ||
        (source->length && !source->data)) return -1;
    dest->offset = *cursor;
    dest->length = source->length;
    if (source->length) memcpy(output + *cursor, source->data, source->length);
    *cursor += source->length;
    output[(*cursor)++] = '\0';
    return 0;
}

int engram_trie_export(const EngramTrie *trie, char *output, size_t output_capacity)
{
    size_t total = engram_trie_export_size(trie);
    if (!trie || !output || !total || total > output_capacity) return -1;

    // Header, contiguous store metadata, contiguous engram metadata, string data.
    size_t stores_offset = sizeof(EngramExportHeader);
    size_t records_offset = stores_offset;
    for (size_t i = 0; i < trie->count; i++)
        if (checked_size_add(&records_offset, sizeof(EngramExportStore))) return -1;

    size_t string_offset = records_offset;
    for (size_t i = 0; i < trie->count; i++)
        for (size_t j = 0; j < trie->stores[i]->count; j++)
            if (checked_size_add(&string_offset, sizeof(EngramExportRecord))) return -1;
    if (string_offset > total) return -1;

    // Build in temporary memory so a failure never exposes a partial export.
    char *data = calloc(total, 1);
    if (!data) return -1;
    EngramExportHeader header;
    memset(&header, 0, sizeof(header));
    header.version = 1;
    header.total_size = total;
    header.store_count = trie->count;
    header.stores_offset = stores_offset;
    memcpy(data, &header, sizeof(header));

    size_t record_cursor = records_offset;
    size_t string_cursor = string_offset;
    for (size_t i = 0; i < trie->count; i++) {
        EngramStore *store = trie->stores[i];
        EngramExportStore metadata;
        memset(&metadata, 0, sizeof(metadata));
        metadata.engrams_offset = record_cursor;
        metadata.engram_count = store->count;
        if (export_string(data, total, &string_cursor, &store->store_id, &metadata.store_id)) goto failure;
        memcpy(data + stores_offset + i * sizeof(metadata), &metadata, sizeof(metadata));

        for (size_t j = 0; j < store->count; j++) {
            Engram *engram = &store->engrams[j];
            EngramExportRecord record;
            memset(&record, 0, sizeof(record));
            if (export_string(data, total, &string_cursor, &engram->id, &record.engram) ||
                export_string(data, total, &string_cursor, &engram->key.key, &record.memkey)) goto failure;
            if (engram->key.associationBank &&
                export_string(data, total, &string_cursor,
                    &engram->key.associationBank->associations, &record.association_bank)) goto failure;
            if (engram->associator) {
                if (export_string(data, total, &string_cursor,
                    &engram->associator->key.key, &record.associator)) goto failure;
                if (engram->associator->key.associationBank &&
                    export_string(data, total, &string_cursor,
                        &engram->associator->key.associationBank->associations,
                        &record.associator_association_bank)) goto failure;
            }
            memcpy(data + record_cursor, &record, sizeof(record));
            record_cursor += sizeof(record);
        }
    }
    if (record_cursor != string_offset || string_cursor != total) goto failure;
    memcpy(output, data, total);
    free(data);
    return 0;

failure:
    free(data);
    return -1;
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

void main_general_cleanup(void) {
    // Successive run() calls retain the mutable matrix. Release it only when
    // the agent ends that session; restore the immutable seed rows.
    matrix_cleanup();
    parser_cleanup_export();
    if (unc_exp) {
        unencoded_free(unc_exp);
        unc_exp = NULL;
    }
}
