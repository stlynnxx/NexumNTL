#include "SymbolTable.h"
#include <limits.h>

#define SEED(s) {s, sizeof(s) - 1, sizeof(s)}

static DynamicBuffers seed_values[26][16] = {
    {SEED("Able"),SEED("able"), SEED("Al"),SEED("al"), SEED("As"), SEED("as"),SEED("At"), SEED("at"), SEED("Ance"), SEED("ance"), SEED("And"), SEED("and"), SEED("Ante"), SEED("ante"), SEED("Anti"), SEED("anti")}, // A, 0
{{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0},{0},{0}}, // B, 1
{SEED("Cede"), SEED("cede"), SEED("Cess"), SEED("cess"), SEED("Circum"), SEED("circum"), SEED("Clude"), SEED("clude"), {0}, {0}, {0}, {0},{0},{0}}, // C, 2
{SEED("Dict"), SEED("dict"), {0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // D ,3
{SEED("Ed"), SEED("ed"), SEED("Er"), SEED("er"), SEED("En"), SEED("en"), {0},{0},{0},{0},{0},{0},{0},{0}}, // E, 4
{SEED("For_"), SEED("Form"), SEED("form"), {0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // F,
{SEED("Gress"), SEED("gress"), {0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // G
{SEED("He"), SEED("he"), {0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // H
{SEED("In"), SEED("in"), SEED("Ing"), SEED("ing"), SEED("Is"), SEED("is"), SEED("Inter"), SEED("inter"), SEED("Intra"), SEED("intra"), {0},{0},{0},{0}}, // I
{SEED("Ject"),SEED("ject"),{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // J
{{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // K
{SEED("Less"), SEED("less"), SEED("Ly"), SEED("ly"),{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // L
{SEED("Magni"), SEED("magni"), SEED("Mark"), SEED("mark"), SEED("Ment"), SEED("ment"), SEED("Micro"), SEED("micro"), SEED("Milli"), SEED("milli"), SEED("Multi"), SEED("multi"),{0},{0}}, // M
{SEED("Ness"), SEED("ness"), SEED("Nd"), SEED("nd"), {0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // N
{SEED("Of"), SEED("of"), SEED("On"), SEED("on"), SEED("Or"), SEED("or"), {0},{0},{0},{0},{0},{0},{0},{0}}, // O
{{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // P
{{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // Q
{SEED("Re"), SEED("re"), SEED("Retro"), SEED("retro"),{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // R
{SEED("Super"), SEED("super"),{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // S
{SEED("Th"), SEED("th"), SEED("That"), SEED("that"), SEED("The"), SEED("the"), SEED("Tion"), SEED("tion"), SEED("To"),SEED("to"), {0},{0},{0},{0}}, // T
{SEED("Un"), SEED("un"), SEED("Under"), SEED("under"),{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // U
{SEED("Vert"), SEED("vert"),{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // V
{SEED("With"), SEED("with"), {0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // W
{{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // X
{{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}}, // Y
{{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0},{0}} // Z
};

static DynamicBuffers seed_codes[26][16] = {
    {SEED("A0"), SEED("A1"), SEED("A2"), SEED("A3"), SEED("A4"), SEED("A5"), SEED("A6"), SEED("A7"), SEED("A8"), SEED("A9"), SEED("AX"), SEED("A11"), SEED("A12"), SEED("A13"), SEED("A14"), SEED("A15")},
    {{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("C0"), SEED("C1"), SEED("C2"), SEED("C3"), SEED("C4"), SEED("C5"), SEED("C6"), SEED("C7"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("D0"), SEED("D1"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("E0"), SEED("E1"), SEED("E2"), SEED("E3"), SEED("E4"), SEED("E5"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("F0"), SEED("F1"), SEED("F2"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("G0"), SEED("G1"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("H0"), SEED("H1"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("I0"), SEED("I1"), SEED("I2"), SEED("I3"), SEED("I4"), SEED("I5"), SEED("I6"), SEED("I7"), SEED("I8"), SEED("I9"), {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("J0"), SEED("J1"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("L0"), SEED("L1"), SEED("L2"), SEED("L3"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("M0"), SEED("M1"), SEED("M2"), SEED("M3"), SEED("M4"), SEED("M5"), SEED("M6"), SEED("M7"), SEED("M8"), SEED("M9"), SEED("MX"), SEED("M11"), {0}, {0}, {0}, {0}},
    {SEED("N0"), SEED("N1"), SEED("N2"), SEED("N3"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("O0"), SEED("O1"), SEED("O2"), SEED("O3"), SEED("O4"), SEED("O5"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("R0"), SEED("R1"), SEED("R2"), SEED("R3"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("S0"), SEED("S1"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("T0"), SEED("T1"), SEED("T2"), SEED("T3"), SEED("T4"), SEED("T5"), SEED("T6"), SEED("T7"), SEED("T8"), SEED("T9"), {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("U0"), SEED("U1"), SEED("U2"), SEED("U3"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("V0"), SEED("V1"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {SEED("W0"), SEED("W1"), {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}},
    {{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}}
};

#undef SEED

// The A row has two immutable seeds beyond MUTABLE_START.
#define MATRIX_ROW(seeds, r) {seeds[r], (r) == A ? 16 : MUTABLE_START, 16}
Table valuesMatrix = { .row = {
    MATRIX_ROW(seed_values, A), MATRIX_ROW(seed_values, B), MATRIX_ROW(seed_values, C), MATRIX_ROW(seed_values, D),
    MATRIX_ROW(seed_values, E), MATRIX_ROW(seed_values, F), MATRIX_ROW(seed_values, G), MATRIX_ROW(seed_values, H),
    MATRIX_ROW(seed_values, I), MATRIX_ROW(seed_values, J), MATRIX_ROW(seed_values, K), MATRIX_ROW(seed_values, L),
    MATRIX_ROW(seed_values, M), MATRIX_ROW(seed_values, N), MATRIX_ROW(seed_values, O), MATRIX_ROW(seed_values, P),
    MATRIX_ROW(seed_values, Q), MATRIX_ROW(seed_values, R), MATRIX_ROW(seed_values, S), MATRIX_ROW(seed_values, T),
    MATRIX_ROW(seed_values, U), MATRIX_ROW(seed_values, V), MATRIX_ROW(seed_values, W), MATRIX_ROW(seed_values, X),
    MATRIX_ROW(seed_values, Y), MATRIX_ROW(seed_values, Z),
} };
Table encodedMatrix = { .row = {
    MATRIX_ROW(seed_codes, A), MATRIX_ROW(seed_codes, B), MATRIX_ROW(seed_codes, C), MATRIX_ROW(seed_codes, D),
    MATRIX_ROW(seed_codes, E), MATRIX_ROW(seed_codes, F), MATRIX_ROW(seed_codes, G), MATRIX_ROW(seed_codes, H),
    MATRIX_ROW(seed_codes, I), MATRIX_ROW(seed_codes, J), MATRIX_ROW(seed_codes, K), MATRIX_ROW(seed_codes, L),
    MATRIX_ROW(seed_codes, M), MATRIX_ROW(seed_codes, N), MATRIX_ROW(seed_codes, O), MATRIX_ROW(seed_codes, P),
    MATRIX_ROW(seed_codes, Q), MATRIX_ROW(seed_codes, R), MATRIX_ROW(seed_codes, S), MATRIX_ROW(seed_codes, T),
    MATRIX_ROW(seed_codes, U), MATRIX_ROW(seed_codes, V), MATRIX_ROW(seed_codes, W), MATRIX_ROW(seed_codes, X),
    MATRIX_ROW(seed_codes, Y), MATRIX_ROW(seed_codes, Z),
} };
#undef MATRIX_ROW

static int row_set_cell(Row *row, size_t col, const char *value);

// Separate a runtime row from its immutable backing before row_set_cell can grow it.
static int matrix_prepare_row(Row *row, DynamicBuffers *seeds)
{
    if (row->cols != seeds) return 0;
    DynamicBuffers *copy = malloc(row->capacity * sizeof(*copy));
    if (!copy) return -1;
    memcpy(copy, seeds, row->capacity * sizeof(*copy));
    row->cols = copy;
    return 0;
}

int matrix_append(int row, const char *value, const char *code)
{
    if (row < A || row > Z || !value || !code) return -1;
    Row *values = &valuesMatrix.row[row];
    Row *encoded = &encodedMatrix.row[row];
    size_t col = values->count;
    if (col != encoded->count || col >= INT_MAX) return -1;
    if (matrix_prepare_row(values, seed_values[row]) ||
        matrix_prepare_row(encoded, seed_codes[row])) return -1;
    if (row_set_cell(values, col, value)) return -1;
    if (row_set_cell(encoded, col, code)) {
        free(values->cols[col].data);
        values->cols[col] = (DynamicBuffers){0};
        values->count = col;
        return -1;
    }
    return 0;
}

void matrix_checkpoint(size_t before[26])
{
    for (int r = A; r <= Z; r++) before[r] = valuesMatrix.row[r].count;
}

void matrix_rollback(const size_t before[26])
{
    for (int r = A; r <= Z; r++) {
        Row *values = &valuesMatrix.row[r];
        Row *encoded = &encodedMatrix.row[r];
        size_t floor = r == A ? 16 : MUTABLE_START;
        size_t keep = before[r] > floor ? before[r] : floor;
        while (values->count > keep) {
            size_t col = --values->count;
            free(values->cols[col].data);
            free(encoded->cols[col].data);
            values->cols[col] = (DynamicBuffers){0};
            encoded->cols[col] = (DynamicBuffers){0};
        }
        encoded->count = values->count;
    }
}

void matrix_cleanup(void)
{
    const size_t empty[26] = {0};
    matrix_rollback(empty);
    for (int r = A; r <= Z; r++) {
        Row *values = &valuesMatrix.row[r];
        Row *encoded = &encodedMatrix.row[r];
        if (values->cols != seed_values[r]) free(values->cols);
        if (encoded->cols != seed_codes[r]) free(encoded->cols);
        *values = (Row){seed_values[r], r == A ? 16 : MUTABLE_START, 16};
        *encoded = (Row){seed_codes[r], r == A ? 16 : MUTABLE_START, 16};
    }
}

/* Morphemes encoded in hex
 * able
 * al
 * as
 * at
 *
 */

char firsts[40] = {'t','i','a','o','e','r','l','m','f','n', 'u'};
char secondaries[80] = {
    'b', 'c', 'd', 'g', 'h', 'j', 'k', 'p', 'q', 's', 'u', 'v', 'w', 'x', 'y', 'z'
};

static int lex_ensure_capacity(DynamicBuffers *buf, size_t extra) {
    if (!buf || buf->length == SIZE_MAX || extra > SIZE_MAX - buf->length - 1) return -1;
    size_t needed = buf->length + extra + 1;
    if (needed <= buf->capacity) {
        return 0;
    }
    size_t capacity = buf->capacity ? buf->capacity : 16;
    while (needed > capacity) {
        if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
    }
    char *tmp = realloc(buf->data, capacity);
    if (!tmp)
        return -1;

    buf->data = tmp;
    buf->capacity = capacity;
    return 0;
}
// append_bytes is for appending raw bytes from the given input
static int lex_append_bytes(DynamicBuffers *buf, char *byte, size_t x) {
    if ((!byte && x) || lex_ensure_capacity(buf, x) != 0) {
        return -1; // failure
    }
    if (x) memcpy(buf->data + buf->length, byte, x);
    buf->length += x;
    buf->data[buf->length] = '\0';
    return 0;
}
// This is an interface for passing a string to append bytes
static int lex_append_string(DynamicBuffers *buf, char *string, size_t x) {
    return lex_append_bytes(buf, string, x);
}
// This is an interface for passing chars to append_bytes
static int lex_append_char(DynamicBuffers *buf, char c) {
    return (lex_append_bytes(buf, &c, 1));
}

// Helper functions
void seed_table(Table *table) {
    if (!table || table == &valuesMatrix || table == &encodedMatrix) return;
    for (int r = 0; r < 26; r++) {
        for (size_t c = 0; c < table->row[r].count && c < valuesMatrix.row[r].count; c++) {
            const char *v = valuesMatrix.row[r].cols[c].data;
            if (!v || strcmp(v, "NULL") == 0) continue;
            row_set(&table->row[r], c, v);
        }
    }
}

int memkey_store_ensure_capacity(MemoryKeyStore *memory_key_store, size_t extra) {
    size_t needed;
    size_t capacity;
    if (!memory_key_store || memory_key_store->memoryKeys.length == SIZE_MAX || extra > SIZE_MAX - memory_key_store->memoryKeys.length - 1) return -1;
    needed = memory_key_store->memoryKeys.length + extra + 1;
    if (needed <= memory_key_store->memoryKeys.capacity) {
        return 0;
    }
    capacity = memory_key_store->memoryKeys.capacity ? memory_key_store->memoryKeys.capacity : 16;
    while (needed > capacity) {
        if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
    }
    char *tmp = realloc(memory_key_store->memoryKeys.data, capacity);
    if (!tmp) {
        return -1;
    }
    memory_key_store->memoryKeys.data = tmp;
    memory_key_store->memoryKeys.capacity = capacity;
    return 0;
}

int memkey_store_append_bytes(MemoryKeyStore *memory_key_store, const char *byte, size_t x) {
    if ((!byte && x) || memkey_store_ensure_capacity(memory_key_store, x) != 0) {
        return -1; // failure
    }
    if (x) memcpy(
        memory_key_store->memoryKeys.data + memory_key_store->memoryKeys.length,
        byte,
        x
    );
    memory_key_store->memoryKeys.length += x;
    memory_key_store->memoryKeys.data[memory_key_store->memoryKeys.length] = '\0';
    return 0;
}



int memkey_store_free(MemoryKeyStore *memoryKeyStore) {
    if (!memoryKeyStore) return -1;
    free(memoryKeyStore->memoryKeys.data);
    free(memoryKeyStore);
    return 0;
}

// This is an interface for passing a string to append bytes
int memkey_store_append_string(MemoryKeyStore *memory_key_store, char *string, size_t x, int control) {
    (void)control;
    return memkey_store_append_bytes(memory_key_store, string, x);
}
// This is an interface for passing chars to append_bytes
int memkey_store_append_char(MemoryKeyStore *memory_key_store, char c, int control) {
    (void)control;
    return memkey_store_append_bytes(memory_key_store, &c,1);
}

MemoryKeyStore* memory_key_store_init() {
    MemoryKeyStore *memory_key_store = malloc(sizeof(MemoryKeyStore));
    if (!memory_key_store) {
        return 0;
    }
    memory_key_store->memoryKeys.length = 0;
    memory_key_store->memoryKeys.capacity = 0;
    memory_key_store->memoryKeys.data = calloc(16, 1);
    if (!memory_key_store->memoryKeys.data) { free(memory_key_store); return NULL; }
    memory_key_store->memoryKeys.capacity = 16;
    return memory_key_store;
}

// The two live tables must only be modified together via matrix_append().
static int matrix_live_row(const Row *row)
{
    for (int r = A; r <= Z; r++)
        if (row == &valuesMatrix.row[r] || row == &encodedMatrix.row[r]) return 1;
    return 0;
}

int row_init(Row *row)
{
    if (!row || matrix_live_row(row)) return -1;
    row->cols = calloc(16, sizeof(DynamicBuffers));
    if (!row->cols) return -1;
    row->count    = 0;
    row->capacity = 16;
    return 0;
}

static int row_set_cell(Row *row, size_t col, const char *value) {
    if (!row || !value || col == SIZE_MAX) return -1;
    if (col >= row->capacity) {
        size_t new_capacity = row->capacity ? row->capacity : 16;
        while (new_capacity <= col) {
            if (new_capacity > SIZE_MAX / 2) return -1;
            new_capacity *= 2;
        }
        if (new_capacity > SIZE_MAX / sizeof(DynamicBuffers)) return -1;
        DynamicBuffers *tmp = realloc(row->cols, sizeof(DynamicBuffers) * new_capacity);
        if (!tmp) return -1;
        memset(tmp + row->capacity, 0,
            (new_capacity - row->capacity) * sizeof(DynamicBuffers));
        row->cols = tmp;
        row->capacity = new_capacity;
    }
    size_t len = strlen(value);
    char *copy = strdup(value);
    if (!copy) return -1;
    DynamicBuffers *cell = &row->cols[col];
    free(cell->data);
    cell->data = copy;
    cell->length = len;
    cell->capacity = len + 1;
    if (col >= row->count) row->count = col + 1;
    return 0;
}

int row_set(Row *row, size_t col, const char *value)
{
    if (matrix_live_row(row)) return -1;
    return row_set_cell(row, col, value);
}

int values_ensure_capacity(DynamicBuffers *buf, size_t extra) {
    if (!buf || buf->length == SIZE_MAX || extra > SIZE_MAX - buf->length - 1) return -1;
    size_t needed = buf->length + extra + 1;
    if (needed <= buf->capacity) {
        return 0;
    }
    size_t capacity = buf->capacity ? buf->capacity : 16;
    while (needed > capacity) {
        if (capacity > SIZE_MAX / 2) return -1;
        capacity *= 2;
    }
    char *tmp = realloc(buf->data, capacity);
    if (!tmp)
        return -1;

    buf->data = tmp;
    buf->capacity = capacity;
    return 0;
}

// append_bytes is for appending raw bytes from the given input
int values_append_bytes(DynamicBuffers *buf, const char *byte, size_t x) {
    if ((!byte && x) || values_ensure_capacity(buf, x) != 0) {
        return -1; // failure
    }
    if (x) memcpy(buf->data + buf->length, byte, x);
    buf->length += x;
    buf->data[buf->length] = '\0';
    return 0;
}

// This is an interface for passing a string to append bytes
int values_append_string(DynamicBuffers *buf, const char *string) {
    return string ? values_append_bytes(buf, string, strlen(string)) : -1;
}

// This is an interface for passing chars to append_bytes
int values_append_char(DynamicBuffers *buf, char c) {
    return (values_append_bytes(buf, &c, 1));
}
/*
void encode_usrmor(DynamicBuffers *buf, Table table, const char morph[]) {
    /*char firstChar = morph[0];
    // I think from here we will need to check the length of the
    // row corrosponding with firstChar and then add one to it and use that
    // index to finish our encoded morpheme which will end up being firstChar + index
    size_t rowCheck = table.row[firstChar].count;
    char checkChar = (char)rowCheck;
    strcat(firstChar, checkChar);


void usrmor_chk(DynamicBuffers *buf, const char morph[]) {
    size_t morphLen = sizeof(morph) / sizeof(morph[0]);
    switch (morphLen) {
        case 0:
            perror("Empty morpheme");
            exit(EXIT_FAILURE);
            break;
        case 1:
            perror("Char error- please append more than a single char");
            exit(EXIT_FAILURE);
            break;
        case 2:

            break;

    }
}
// This is for adding morphemes to the valuesMatrix
// Pass routeFlag as 0 for appending bytes, 1 for appending a char, and 2 for appending a string
int add_morph(DynamicBuffers *buf, const char *morph, int routeFlag) {
    switch (routeFlag) {
        case 0:
            values_append_bytes(buf, morph, (strlen(morph) + 1));
            break;
        case 1:
            values_append_char(buf, morph[0]);
            break;
        case 2:
            values_append_string(buf, morph);
            break;
        default:
            return -1;
            break;
    }
}
*/