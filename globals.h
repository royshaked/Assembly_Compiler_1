#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Constants */
#define MAX_LINE_LENGTH 81
#define MAX_LABEL_LENGTH 31
#define MAX_MACRO_NAME 31
#define MAX_MACRO_LINES 100
#define MEMORY_SIZE 4096
#define INITIAL_IC 100
#define MAX_SYMBOLS 500
#define MAX_EXTERNALS 100

/* Attribute types for encoding */
typedef enum {
    ABSOLUTE = 'A',
    RELOCATABLE = 'R',
    EXTERNAL = 'E'
} AttributeType;

/* Addressing modes */
typedef enum {
    IMMEDIATE = 0,
    DIRECT = 1,
    RELATIVE = 2,
    REGISTER_DIRECT = 3
} AddressingMode;

/* Symbol attributes */
typedef enum {
    CODE_ATTR,
    DATA_ATTR,
    EXTERNAL_ATTR,
    ENTRY_ATTR
} SymbolAttribute;

/* Instruction structure */
typedef struct {
    char *name;
    int opcode;
    int funct;
    int operands; /* 0, 1, or 2 */
} Instruction;

/* Symbol table entry */
typedef struct {
    char name[MAX_LABEL_LENGTH + 1];
    int address;
    SymbolAttribute attribute;
    int is_entry;
} Symbol;

/* Macro structure */
typedef struct {
    char name[MAX_MACRO_NAME + 1];
    char *lines[MAX_MACRO_LINES];
    int line_count;
} Macro;

/* Memory word with attribute */
typedef struct {
    unsigned int value : 12;
    AttributeType attribute;
} MemoryWord;

/* Global variables */
extern Instruction instruction_table[];
extern int instruction_count;
extern Symbol symbol_table[];
extern int symbol_count;
extern MemoryWord code_image[];
extern MemoryWord data_image[];
extern int IC;
extern int DC;
extern int error_found;

/* External references tracking */
typedef struct {
    char name[MAX_LABEL_LENGTH + 1];
    int address;
} ExternalRef;

extern ExternalRef external_refs[];
extern int external_ref_count;

#endif
