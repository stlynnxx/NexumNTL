//
// Created by steviexx on 3/31/26.
//
#include "Parser.h"
#include "../Usrmor/usermorpheme.h"
// #include "../SourceGenerator/SourceGenerator.h"
#include "../Compressor/compressorhelpers.h"
#include "../SymbolTable/SymbolTable.h"
#include <math.h>
#include <limits.h>
#include <wctype.h>
#include "parserhelpers.h"
#include "../Usrmor/usrmorhelpers.h"

Export *parser_export = NULL;

Symbols row;
LineParseFlags lineParseFlags;

int set_wc(InputForm *form, char *wC) {
    if (!form || !wC) return -1;
    return in_append_bytes(form, wC, strlen(wC), wC_flag);
}
int row_parse (char key, Symbols *symbols) {
    if (!symbols || key < 'A' || key > 'Z') {
        return -1;
    }
    *symbols = (Symbols)(key - 'A');
    return 1;
}

/* Append both parts of a mutable entry, or leave its coordinate unused. */
static int append_morpheme(const char *value, int row, int col)
{
    if (!value || row < A || row > Z || col < MUTABLE_START ||
        col == INT_MAX || (size_t)col != valuesMatrix.row[row].count) return -1;
    // The decimal index can grow beyond two digits; preserve X for index 10.
    char code[sizeof(int) * CHAR_BIT + 2];
    int n = col == 10 ? snprintf(code, sizeof(code), "%cX", 'A' + row) :
                       snprintf(code, sizeof(code), "%c%d", 'A' + row, col);
    if (n < 0 || (size_t)n >= sizeof(code)) return -1;
    return matrix_append(row, value, code);
}

int append_to_matrix(InputForm *form, Symbols row, int col_idx) {
    if (!form || row < A || row > Z || col_idx < MUTABLE_START ||
        (size_t)col_idx != valuesMatrix.row[row].count || !form->associations.data || !form->associations.length ||
        toupper((unsigned char)form->associations.data[0]) != 'A' + (int)row)
        return -1;
    return append_morpheme(form->associations.data, (int)row, col_idx);
}

int matrix_parse(InputForm *form, FILE *in_file) {
    if (!form || !in_file) return -1;
    ParserBuffers *pbuffers = pbuffers_init();
    if (!pbuffers) return -1;
    size_t matrix_before[26];
    matrix_checkpoint(matrix_before);
    int result = -1;
    int ch;
    while ((ch = fgetc(in_file)) != EOF) {
        if (!pbuffers->line.length && isspace((unsigned char)ch)) continue;
        if (pbuff_append_char(pbuffers, (char)ch, 3)) goto cleanup;
        if (ch != SEMICOLON) continue;
        if (line_parse(NULL, pbuffers, form, NULL) != 0 ||
            form->memoryKey.length != 1 ||
            form->memoryKey.data[0] < 'A' || form->memoryKey.data[0] > 'Z' ||
            form->associators.length) goto cleanup;
        size_t position = 0;
        Morpheme term;
        while (extract_morpheme(form->associations.data, form->associations.length,
                                &position, &term)) {
            char *value = strndup(form->associations.data + term.start, term.length);
            if (!value) goto cleanup;
            int r, c;
            int valid = toupper((unsigned char)value[0]) == form->memoryKey.data[0]
                        && morpheme_index(value, &r, &c) == 0;
            free(value);
            if (!valid) goto cleanup;
        }
        pbuffers->line.length = 0;
        pbuffers->line.data[0] = '\0';
    }
    if (!ferror(in_file) && !pbuffers->line.length) result = 0;
cleanup:
    if (result != 0) matrix_rollback(matrix_before);
    pbuff_free(pbuffers);
    return result;
}


// This will be for checking if a given search term is within the values matrix

/* Lookup or register a morpheme in its existing matrix row.
 * Never overwrite seed values; extend the selected row as needed. */
int morpheme_index(const char *searchTerm, int *found_row, int *found_col)
{
    if (!searchTerm || !searchTerm[0] || !found_row || !found_col) return -1;
    int row = toupper((unsigned char)searchTerm[0]) - 'A';
    if (row < 0 || row >= 26) return -1;
    for (const unsigned char *p = (const unsigned char *)searchTerm; *p; ++p)
        if (!isalnum(*p) && *p != '_') return -1;

    size_t cols = valuesMatrix.row[row].count;
    for (size_t j = 0; j < cols; j++) {
        if (valuesMatrix.row[row].cols[j].data && strcmp(valuesMatrix.row[row].cols[j].data, searchTerm) == 0) {
            *found_row = row;
            *found_col = (int)j;
            return 0;
        }
    }

    // Append after the last assigned coordinate, preserving reserved slots.
    if (cols >= INT_MAX || append_morpheme(searchTerm, row, (int)cols)) return -1;
    *found_row = row;
    *found_col = (int)cols;
    return 0;
}

const char *valuesSearch(const char *searchTerm)
{
    int r, c;
    if (morpheme_index(searchTerm, &r, &c) != 0) return NULL;
    return encodedMatrix.row[r].cols[c].data;
}

// Loads a row associated with a given wC into compArray
void look(ParserBuffers pbuffers, char wC)
{
    int r = toupper((unsigned char)wC) - 'A';
    if (r < 0 || r >= 26 || !pbuffers.compArray.data) return;
    size_t limit = valuesMatrix.row[r].count;
    if (limit > pbuffers.compArray.capacity) limit = pbuffers.compArray.capacity;
    for (size_t i = 0; i < limit; i++)
        pbuffers.compArray.data[i] = valuesMatrix.row[r].cols[i].data ? valuesMatrix.row[r].cols[i].data[0] : '\0';
}

int increment(int breakdownIdx, char wC, Organizer *lexerbreakdown, int direction, Builder *builder)
{
    (void)wC;
    if (!lexerbreakdown || !builder || breakdownIdx < 0 || breakdownIdx == INT_MAX) return -1;
    DynamicBuffers *buffer = direction == 1 ? &lexerbreakdown->associations :
                             direction == 2 ? &lexerbreakdown->workingAssociators :
                             &lexerbreakdown->memoryKey;
    breakdownIdx++;
    if ((size_t)breakdownIdx >= buffer->length) return -1;
    return builder_append_char(builder, buffer->data[breakdownIdx], direction) ? -1 : breakdownIdx;
}

//
char row_translate(int row)
{
    static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    if (row < 0 || row >= 26)
    {
        return '\0';
    }
    return alphabet[row];
}

void engram_nexc_encode(MemoryKeyStore *memory_key_store, int struct_flag) {
    unsigned char trans_row;
    unsigned char encodedMorpheme[2];

}

//
int nexc_encode(InputForm *form, FILE *export_file, int struct_flag)
{
    (void)export_file;
    if (!form || form->found_row < 0 || form->found_row >= 26 ||
        form->found_i < 0 || (size_t)form->found_i >= valuesMatrix.row[form->found_row].count ||
        !valuesMatrix.row[form->found_row].cols[form->found_i].data) return -1;
    const char *code = encodedMatrix.row[form->found_row].cols[form->found_i].data;
    if (!code) return -1;
    return in_append_string(form, code, strlen(code), struct_flag);
}

//

bool terminal_to_nexc_verify(InputForm *form, FILE *export_file, int rowSiZe, int row, int struct_flag, bool return_bool)
{
    (void)return_bool;
    if (!form || row < 0 || row >= 26 || rowSiZe < 0 || (size_t)rowSiZe > valuesMatrix.row[row].count) return false;
    DynamicBuffers *buffer = NULL;
    switch (struct_flag) {
        case 0: buffer = &form->memoryKey; break;
        case 1: buffer = &form->associations; break;
        case 2: buffer = &form->associators; break;
        case 3: buffer = &form->memoryKeyBuffer; break;
        case 4: buffer = &form->associationBuffer; break;
        case 5: buffer = &form->associatorBuffer; break;
        default: return false;
    }
    if (!buffer->data || !buffer->length) return false;
    for (int i = 0; i < rowSiZe; i++) {
        if (valuesMatrix.row[row].cols[i].data && strlen(valuesMatrix.row[row].cols[i].data) == buffer->length &&
            memcmp(buffer->data, valuesMatrix.row[row].cols[i].data, buffer->length) == 0) {
            form->found_i = i;
            form->found_row = row;
            return true;
        }
    }
    form->wC.length = 0;
    if (in_append_bytes(form, buffer->data, buffer->length, wC_flag)) return false;
    return terminal_to_nexc_usrmor_add_p(form, NULL, export_file, -1, false);
}




bool terminal_to_nexc_match(InputForm *form, FILE* export_file,int struct_flag, char firstLetter, bool return_bool)
{
    size_t rowSize;
    firstLetter = (char)toupper((unsigned char)firstLetter);
    switch (firstLetter) {
        case 'A':
                rowSize = valuesMatrix.row[A].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, A,  struct_flag, return_bool);
                break;
            case 'B':
                rowSize = valuesMatrix.row[B].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, B,  struct_flag,return_bool);
                break;
            case 'C':
                rowSize = valuesMatrix.row[C].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, C,  struct_flag, return_bool);
                break;
            case 'D':
                rowSize = valuesMatrix.row[D].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, D,  struct_flag, return_bool);
                break;
            case 'E':
                rowSize = valuesMatrix.row[E].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, E,  struct_flag, return_bool);
                break;
            case 'F':
                rowSize = valuesMatrix.row[F].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, F,  struct_flag, return_bool);
                break;
            case 'G':
                rowSize = valuesMatrix.row[G].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, G,  struct_flag, return_bool);
                break;
            case 'H':
                rowSize = valuesMatrix.row[H].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, H,  struct_flag, return_bool);
                break;
            case 'I':
                rowSize = valuesMatrix.row[I].count;
                return_bool = terminal_to_nexc_verify(form, export_file,rowSize, I,  struct_flag, return_bool);
                break;
            case 'J':
                rowSize = valuesMatrix.row[J].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, J,  struct_flag, return_bool);
                break;
            case 'K':
                rowSize = valuesMatrix.row[K].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, K,  struct_flag, return_bool);
                break;
            case 'L':
                rowSize = valuesMatrix.row[L].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, L,  struct_flag,  return_bool);
                break;
            case 'M':
                rowSize = valuesMatrix.row[M].count;
                return_bool = terminal_to_nexc_verify(form,export_file,rowSize, M,  struct_flag, return_bool);
                break;
            case 'N':
                rowSize = valuesMatrix.row[N].count;
                return_bool = terminal_to_nexc_verify(form, export_file,rowSize, N,  struct_flag, return_bool);
                break;
            case 'O':
                rowSize = valuesMatrix.row[O].count;
                return_bool = terminal_to_nexc_verify(form,export_file,rowSize, O,  struct_flag,return_bool);
                break;
            case 'P':
                rowSize = valuesMatrix.row[P].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, P,  struct_flag, return_bool);
                break;
            case 'Q':
                rowSize = valuesMatrix.row[Q].count;
                return_bool = terminal_to_nexc_verify(form, export_file, rowSize, Q,  struct_flag, return_bool);
                break;
            case 'R':
                rowSize = valuesMatrix.row[R].count;
                return_bool = terminal_to_nexc_verify(form, export_file, rowSize, R,  struct_flag, return_bool);
                break;
            case 'S':
                rowSize = valuesMatrix.row[S].count;
                return_bool = terminal_to_nexc_verify(form, export_file, rowSize, S,  struct_flag, return_bool);
                break;
            case 'T':
                rowSize = valuesMatrix.row[T].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, T,  struct_flag, return_bool);
                break;
            case 'U':
                rowSize = valuesMatrix.row[U].count;
                return_bool = terminal_to_nexc_verify(form, export_file, rowSize, U,  struct_flag, return_bool);
                break;
            case 'V':
                rowSize = valuesMatrix.row[V].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, V,  struct_flag, return_bool);
                break;
            case 'W':
                rowSize = valuesMatrix.row[W].count;
                return_bool = terminal_to_nexc_verify(form,export_file, rowSize, W,  struct_flag, return_bool);
                break;
            case 'X':
                rowSize = valuesMatrix.row[X].count;
                return_bool = terminal_to_nexc_verify(form, export_file, rowSize, X,  struct_flag, return_bool);
                break;
            case 'Y':
                rowSize = valuesMatrix.row[Y].count;
                return_bool = terminal_to_nexc_verify(form, export_file, rowSize, Y,  struct_flag, return_bool);
                break;
            case 'Z':
                rowSize = valuesMatrix.row[Z].count;
                return_bool = terminal_to_nexc_verify(form, export_file, rowSize, Z,  struct_flag, return_bool);
                break;
            default:
                fprintf(stderr, "Terminal to .nexc match failure\n");
                return false;

    }
    return return_bool;
}

//
Export* encode(Export *export, InputForm *form, int foundI, int row, int flag)
{
    (void)form;
    (void)flag;
    if (!export || row < 0 || row >= 26 || foundI < 0 || (size_t)foundI >= valuesMatrix.row[row].count ||
        !valuesMatrix.row[row].cols[foundI].data) return NULL;
    const char *code = encodedMatrix.row[row].cols[foundI].data;
    if (!code) return NULL;
    if (infile_to_nexc_exp_append_bytes(export, (unsigned char *)code, strlen(code), 3)) return NULL;
    return export;
}

//
Export* verify(Export *export,InputForm *form,FILE *export_file,ParserBuffers *pbuffers,size_t rowSize,int row,int flag)
{
    if (!export || !pbuffers || !pbuffers->Buffers.data ||
        !pbuffers->Buffers.length || row < 0 || row >= 26 || rowSize > valuesMatrix.row[row].count)
        return NULL;
    for (size_t i = 0; i < rowSize; i++) {
        if (valuesMatrix.row[row].cols[i].data && strlen(valuesMatrix.row[row].cols[i].data) == pbuffers->Buffers.length &&
            memcmp(pbuffers->Buffers.data, valuesMatrix.row[row].cols[i].data, pbuffers->Buffers.length) == 0)
            return encode(export, form, (int)i, row, flag);
    }
    return usrmor_add_p(form, export, export_file, pbuffers,
                       pbuffers->Buffers.data, -1, flag) == 0 ? export : NULL;
}

//
Export* match(Export *export,InputForm *form,FILE *export_file,int flag,ParserBuffers *pbuffers)
{
    size_t rowSize;
    int row;

    if (pbuffers == NULL ||
        pbuffers->Buffers.data == NULL ||
        pbuffers->Buffers.length == 0)
    {
        return NULL;
    }

    char workSelect = (char)toupper(
        (unsigned char)pbuffers->Buffers.data[0]
    );

    switch (workSelect)
    {
        case 'A': row = A; rowSize = valuesMatrix.row[A].count; break;
        case 'B': row = B; rowSize = valuesMatrix.row[B].count; break;
        case 'C': row = C; rowSize = valuesMatrix.row[C].count; break;
        case 'D': row = D; rowSize = valuesMatrix.row[D].count; break;
        case 'E': row = E; rowSize = valuesMatrix.row[E].count; break;
        case 'F': row = F; rowSize = valuesMatrix.row[F].count; break;
        case 'G': row = G; rowSize = valuesMatrix.row[G].count; break;
        case 'H': row = H; rowSize = valuesMatrix.row[H].count; break;
        case 'I': row = I; rowSize = valuesMatrix.row[I].count; break;
        case 'J': row = J; rowSize = valuesMatrix.row[J].count; break;
        case 'K': row = K; rowSize = valuesMatrix.row[K].count; break;
        case 'L': row = L; rowSize = valuesMatrix.row[L].count; break;
        case 'M': row = M; rowSize = valuesMatrix.row[M].count; break;
        case 'N': row = N; rowSize = valuesMatrix.row[N].count; break;
        case 'O': row = O; rowSize = valuesMatrix.row[O].count; break;
        case 'P': row = P; rowSize = valuesMatrix.row[P].count; break;
        case 'Q': row = Q; rowSize = valuesMatrix.row[Q].count; break;
        case 'R': row = R; rowSize = valuesMatrix.row[R].count; break;
        case 'S': row = S; rowSize = valuesMatrix.row[S].count; break;
        case 'T': row = T; rowSize = valuesMatrix.row[T].count; break;
        case 'U': row = U; rowSize = valuesMatrix.row[U].count; break;
        case 'V': row = V; rowSize = valuesMatrix.row[V].count; break;
        case 'W': row = W; rowSize = valuesMatrix.row[W].count; break;
        case 'X': row = X; rowSize = valuesMatrix.row[X].count; break;
        case 'Y': row = Y; rowSize = valuesMatrix.row[Y].count; break;
        case 'Z': row = Z; rowSize = valuesMatrix.row[Z].count; break;

        default:
            fprintf(stderr, "Unknown matrix selection: %c\n", workSelect);
            return NULL;
    }

    return verify(export, form, export_file, pbuffers, rowSize, row, flag);
}

int newCheck(Export *exp, int breakdownIdx, int scratchOneIdx, int writeFlag, Builder *builderr, Organizer *lexerbreakdown, ParserBuffers *pbuffers, int incrementFlag) {
    (void)scratchOneIdx;
    (void)lexerbreakdown;
    (void)incrementFlag;
    if (!exp || !builderr || !pbuffers || breakdownIdx < 0 ||
        (size_t)breakdownIdx >= builderr->wC.length) return -1;
    size_t i = (size_t)breakdownIdx;
    while (i < builderr->wC.length &&
           (isalnum((unsigned char)builderr->wC.data[i]) || builderr->wC.data[i] == '_')) i++;
    if (i == (size_t)breakdownIdx || i > INT_MAX) return -1;
    pbuffers->Buffers.length = 0;
    exp->encodedMorpheme.length = 0;
    if (pbuff_append_bytes(pbuffers, builderr->wC.data + breakdownIdx, i - breakdownIdx, 2) ||
        !match(exp, NULL, NULL, writeFlag, pbuffers)) return -1;
    return (int)i;
}

void parse(Organizer *breakdown, Export *exp, Builder *builderr, ParserBuffers *pbuffers) {
    (void)builderr;
    if (!breakdown || !exp || !pbuffers || !breakdown->memoryKey.length) return;
    InputForm *form = input_init();
    if (!form) return;
    pbuffers->line.length = 0;
    // Existing Organizer holds separate comma-delimited banks; the active record
    // parser consumes the same syntax used by the source generator.
    FILE *record = tmpfile();
    if (!record) { input_free(form); return; }
    if (in_append_bytes(form, breakdown->memoryKey.data, breakdown->memoryKey.length, memoryKey) ||
        in_append_bytes(form, breakdown->associations.data, breakdown->associations.length, associations)) goto cleanup;
    size_t pos = 0;
    Morpheme term;
    while (extract_morpheme(breakdown->workingAssociators.data, breakdown->workingAssociators.length, &pos, &term)) {
        if (form->associations.length && in_append_char(form, COMMA, associations)) goto cleanup;
        if (in_append_char(form, ASSOCIATOR, associations) ||
            in_append_bytes(form, breakdown->workingAssociators.data + term.start, term.length, associations)) goto cleanup;
    }
    if (format(record, form, 0) < 0 || fseek(record, 0, SEEK_SET)) goto cleanup;
    int c;
    while ((c = fgetc(record)) != EOF)
        if (pbuff_append_char(pbuffers, (char)c, 3)) goto cleanup;
    (void)line_parse(exp, pbuffers, form, NULL);
cleanup:
    fclose(record);
    input_free(form);
}

// I need to redo cleanup after I'm done working in other parts, i'm sure there will be changes that need to be made
void parser_cleanup_export(void) {
    if (parser_export) {
        export_form_free(parser_export);
        parser_export = NULL;
    }
}
Export* get_parser_export(void) {
    return parser_export;
}

int prun(void)
{
    // This legacy interface does not receive an Organizer or source file.
    // Do not manufacture a successful export from an empty input.
    fprintf(stderr, "prun has no source input; use run() or line_parse().\n");
    return -1;
}


