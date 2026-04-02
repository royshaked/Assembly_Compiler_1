#ifndef UTILS_H
#define UTILS_H

#include "globals.h"

/* String utilities */
char *trim(char *str);
int is_empty_or_comment(const char *line);
int is_label(const char *str);
char *extract_label(char *line, char *label);
int is_register(const char *str);
int get_register_num(const char *str);

/* Symbol table functions */
int add_symbol(const char *name, int address, SymbolAttribute attr);
Symbol *find_symbol(const char *name);
void update_data_symbols(int ic_final);

/* Instruction helpers */
Instruction *find_instruction(const char *name);
int is_valid_number(const char *str);
int parse_number(const char *str);

/* File utilities */
FILE *open_file(const char *filename, const char *mode);
void create_filename(char *dest, const char *base, const char *ext);

/* Error handling */
void report_error(const char *msg, int line_num);

#endif
