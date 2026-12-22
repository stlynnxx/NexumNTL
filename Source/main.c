#include <stdio.h>
#include "main.h"

#include <dirent.h>

#include "mainhelpers.h"
#include "SourceGenerator/SGruninterface.h"
#include "Lexer/Lexer.h"
#include "SymbolTable/SymbolTable.h"
#include "SourceGenerator/SourceGenerator.h"
#include "Parser/Parser.h"
#include "Parser/parserhelpers.h"
#include "Compressor/compressor.h"
#include <limits.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include "SourceGenerator/SGhelpers.h"

/*
 *Input will be coming in in multiple manners.
 *
 *  Agentic Inputs
 *  Terminal -> nexfile/nexcfile (classic source generation)
 *  Terminal -> usrmor
 *  Nexfile parsing -> append to valuesMatrix
 *
 *  Agentic Inputs
 *  - Agentic Values Matrix Loading
 *      - This is loading a given user modified values matrix to be used in place of the default values matrix
 *      - Since we have an immutable range and mutable range, I think we can do it by taking it loaded in via
 *      file and taking everything in the mutable range and appending it into the mutable range for the C side
 *      matrix for that given run only.
 *
 *  - Morpheme compressing and appending to agentic valuesMatrix
 */

OutType outType;

static InputForm* new_input_form(void) {
    InputForm* input_form = input_init();
    return input_form;
}

//
int terminal_to_nexfile(InputForm *form, FILE *export_file, int intype)
{
    switch (intype) {
        case NEX:
        case NEXC:
            return sgRun(form, export_file, intype, false, TERMINAL_IN);
        default:
            fprintf(stderr, "Invalid output type\n");
            return -1;
    }
}

FILE* load_vocab_file(const char *vocab_path) {
    return vocab_path ? fopen(vocab_path, "r") : NULL;
}

int run(int agency_opt, const char *morpheme, int *encoded_value, int agent_morpheme_opt, int agent_output_opt, char *output,
    size_t output_capacity, char vocab_file_name[256])
{
    (void)encoded_value; // No integer encoding contract exists in the current interface.
    FILE *in_file = NULL;
    FILE *export_file = NULL;
    FILE *vocab_fp = NULL;
    InputForm *form = new_input_form();
    ParserBuffers *pbuffers = pbuffers_init();
    EngramTrie *engram_trie = NULL;
    EngramStore *store = NULL;
    int result = -1;
    int intype = -1;
    int outtype = -1;
    char temp_path[PATH_MAX] = {0};
    size_t matrix_before[26];
    matrix_checkpoint(matrix_before);
    if (!form || !pbuffers) goto cleanup;

    // Preserve AGENT_OPT, and the AGENT input enum used by the previous run().
    if (agency_opt == AGENT_OPT || agency_opt == AGENT) {
        switch (agent_morpheme_opt) {
            case RAW_MORP: {
                if (!morpheme || !*morpheme || !output || strlen(morpheme) >= output_capacity)
                    goto cleanup;
                // Load the agent matrix into the runtime matrix first.
                in_file = file_handler(form, 2);
                if (!in_file || matrix_parse(form, in_file)) goto cleanup;
                int row, col;
                if (morpheme_index(morpheme, &row, &col)) goto cleanup;
                memcpy(output, valuesMatrix.row[row].cols[col].data, strlen(morpheme) + 1);
                result = 0;
                goto cleanup;
            }
            case MATRIX_OPT:
                in_file = file_handler(form, 2);
                if (!in_file || matrix_parse(form, in_file)) goto cleanup;
                result = 0;
                goto cleanup;
            case AGENT_FILE:
                intype = FILE_IN;
                outtype = agent_output_opt;
                if (outtype != NEXC) {
                    fprintf(stderr, "File-to-.nex conversion is not implemented.\n");
                    goto cleanup;
                }
                if (get_filename(form, outtype, INPUT_OPT) ||
                    get_filename(form, outtype, OUTPUT_OPT)) goto cleanup;
                break;
            case ENGRAM_CREATE:
                agency_opt = ENGRAM_CREATE;
                break;
            default:
                fprintf(stderr, "Invalid agent option.\n");
                goto cleanup;
        }
    } else if (agency_opt == HUMAN_OPT) {
        intype = read_choice("Input (0 = terminal, 1 = file): ", 0, 1);
        outtype = read_choice("Output (0 = .nex, 1 = .nexc): ", 0, 1);
        if (intype < 0 || outtype < 0) goto cleanup;
        if (intype == FILE_IN && outtype == NEX) {
            fprintf(stderr, "File-to-.nex conversion is not implemented.\n");
            goto cleanup;
        }
        if (get_filename(form, outtype, OUTPUT_OPT)) goto cleanup;
        if (intype == FILE_IN && get_filename(form, outtype, INPUT_OPT)) goto cleanup;
    } else if (agency_opt != ENGRAM_CREATE) {
        fprintf(stderr, "Invalid agency option.\n");
        goto cleanup;
    }

    if (agency_opt == ENGRAM_CREATE) {
        if (!vocab_file_name || !output || !output_capacity) goto cleanup;
        size_t length = strnlen(vocab_file_name, 256);
        if (!length || length >= 256 || strchr(vocab_file_name, '/') ||
            strchr(vocab_file_name, '\\')) goto cleanup;
        bool encoded = length > 5 && strcmp(vocab_file_name + length - 5, ".nexc") == 0;
        if (!encoded && !(length > 4 && strcmp(vocab_file_name + length - 4, ".nex") == 0))
            goto cleanup;
        char vocab_path[PATH_MAX];
        const char *base = VOCAB_DIR;
        int n;
        if (base[0] == '~' && base[1] == '/') {
            const char *home = getenv("HOME");
            if (!home) goto cleanup;
            n = snprintf(vocab_path, sizeof(vocab_path), "%s/%s/%s", home, base + 2, vocab_file_name);
        } else {
            n = snprintf(vocab_path, sizeof(vocab_path), "%s/%s", base, vocab_file_name);
        }
        if (n < 0 || (size_t)n >= sizeof(vocab_path)) goto cleanup;
        vocab_fp = load_vocab_file(vocab_path);
        if (!vocab_fp) goto cleanup;

        // Encoded vocabulary requires the same matrix that encoded it.
        // The immutable matrix is always available; load the supplied mutable matrix if present.
        if (encoded) {
            in_file = file_handler(form, 2);
            if (in_file && matrix_parse(form, in_file)) goto cleanup;
        }
        engram_trie = engram_trie_init();
        if (!engram_trie) goto cleanup;
        unsigned int store_number = (unsigned int)(engram_trie->count + 1);
        store = vocab_file_parse_mode(vocab_fp, store_number, encoded);
        if (!store || engram_trie_add_store(engram_trie, store)) goto cleanup;
        store = NULL; // Trie owns the store.
        result = engram_trie_export(engram_trie, output, output_capacity);
        goto cleanup;
    }

    // Human and agent file paths use the same existing compressor.
    if (intype == FILE_IN) {
        in_file = file_handler(form, 0);
        if (!in_file) goto cleanup;
    }

    // Write to a sibling temporary file; parsing failure must not truncate a
    // valid previous output. Rename only after the generator succeeds.
    int n = snprintf(temp_path, sizeof(temp_path), "%s.tmp.XXXXXX", form->output_filepath.data);
    if (n < 0 || (size_t)n >= sizeof(temp_path)) { temp_path[0] = '\0'; goto cleanup; }
    int fd = mkstemp(temp_path);
    if (fd < 0) { temp_path[0] = '\0'; goto cleanup; }
    export_file = fdopen(fd, "w");
    if (!export_file) { close(fd); goto cleanup; }
    int generated;
    if (intype == TERMINAL_IN) generated = terminal_to_nexfile(form, export_file, outtype);
    else generated = comp_from_file_append_bytes(form, pbuffers, in_file, export_file, outtype);
    if (generated != 0 || ferror(export_file)) goto cleanup;
    int close_result = fclose(export_file);
    export_file = NULL;
    if (close_result != 0 || rename(temp_path, form->output_filepath.data) != 0) goto cleanup;
    temp_path[0] = '\0';
    result = 0;

cleanup:
    if (in_file) fclose(in_file);
    if (vocab_fp) fclose(vocab_fp);
    if (export_file) fclose(export_file);
    if (temp_path[0]) unlink(temp_path);
    engram_store_free(store);
    engram_trie_free(engram_trie);
    pbuff_free(pbuffers);
    input_free(form);
    if (result != 0) {
        // Keep successful insertions across calls, but never retain partially
        // imported terms from a failed operation.
        matrix_rollback(matrix_before);
        fprintf(stderr, "NTL operation failed.\n");
    }
    return result;
}
