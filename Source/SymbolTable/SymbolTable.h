#ifndef SymbolTable_H
#define SymbolTable_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 256

typedef struct {
    char *data;
    size_t length;
    size_t capacity;
} DynamicBuffers;

typedef enum {
    OPENBRACE = '{',
    CLOSEBRACE = '}',
    SEMICOLON = ';',
    NAMETOKEN = '\'',
    COMMA = ',',
    ASSOCIATOR = '@',
    LINEDELMITER = '\n',
    ENDOFFILE = '0',
    COLON = ':',
    SPACE = ' ',
    IMMUTABLE_MAX = 13,
    MUTABLE_START = 14,
    A = 0,
    B = 1,
    C = 2,
    D = 3,
    E = 4,
    F = 5,
    G = 6,
    H = 7,
    I = 8,
    J = 9,
    K = 10,
    L = 11,
    M = 12,
    N = 13,
    O = 14,
    P = 15,
    Q = 16,
    R = 17,
    S = 18,
    T = 19,
    U = 20,
    V = 21,
    W = 22,
    X = 23,
    Y = 24,
    Z = 25,
} Symbols;

extern const char alphas[];
extern const int alphasLength;
// The following struct will be for engrams objects passed back to agents for use internally

typedef struct {
    DynamicBuffers associations;
} AssociationBank;

typedef struct {
    DynamicBuffers key;
    AssociationBank *associationBank;
} MemoryKey;

typedef struct {
    MemoryKey key;
    MemoryKey *associationBank;
} Associator;

typedef DynamicBuffers EngramID;

typedef struct {
    EngramID id;
    MemoryKey key;
    MemoryKey *associationBank;
    Associator *associator;
} Engram;

typedef struct {
    DynamicBuffers memkey_store;
    DynamicBuffers association_store;
    DynamicBuffers store_id;
    Engram *engrams;
    size_t count;
    size_t capacity;
    unsigned int branch_number;
} EngramStore;

typedef struct {
    DynamicBuffers memoryKeys;
} MemoryKeyStore;

typedef struct {
    EngramStore **stores;
    size_t count;
    size_t capacity;
} EngramTrie;

typedef struct {
    uint32_t version;
    uint64_t total_size;
    uint64_t store_count;
    uint64_t stores_offset;
} EngramExportHeader;

typedef struct {
    uint64_t offset;
    uint64_t length;
} EngramExportString;

typedef struct {
    EngramExportString store_id;
    uint64_t engrams_offset;
    uint64_t engram_count;
} EngramExportStore;

typedef struct {
    EngramExportString engram;
    EngramExportString memkey;
    EngramExportString associator;
    EngramExportString association_bank;
    EngramExportString associator_association_bank;
} EngramExportRecord;


// These structs are the buffer for the matrix; only columns need to be expanded.
typedef struct {
    DynamicBuffers *cols;
    size_t count;
    size_t capacity;
} Row;

typedef struct {
    Row row[26];
} Table;
char *valuesMatrix[26][16];
char *encodedMatrix[26][14];
int hexMatrix[40][40];
int countsMatrix[26][14];
char firsts[40];
char secondaries[80];
inline void seed_table(Table *table);
inline int row_init(Row *row);
inline int row_set(Row *row, size_t col, const char *value);
inline int values_append_string(DynamicBuffers *buf, const char *string);
#endif // SymbolTable_H