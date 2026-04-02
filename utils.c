#include "utils.h"

/* Trim whitespace from both ends */
char *trim(char *str) {
    char *end;
    while(isspace((unsigned char)*str)) str++;
    if(*str == 0) return str;
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    return str;
}

/* Check if line is empty or comment */
int is_empty_or_comment(const char *line) {
    const char *p = line;
    while(isspace((unsigned char)*p)) p++;
    return (*p == '\0' || *p == ';');
}

/* Check if string is a valid label definition */
int is_label(const char *str) {
    int len;
    int i;
    if (!str || !isalpha((unsigned char)str[0])) return 0;
    len = strlen(str);
    if (len > MAX_LABEL_LENGTH) return 0;
    for (i = 0; i < len; i++) {
        if (!isalnum((unsigned char)str[i])) return 0;
    }
    return 1;
}

/* Extract label from line if exists, return pointer after label */
char *extract_label(char *line, char *label) {
    char *colon = strchr(line, ':');
    char *temp;
    if (!colon) {
        label[0] = '\0';
        return line;
    }
    *colon = '\0';
    temp = trim(line);
    strcpy(label, temp);
    return colon + 1;
}

/* Check if string is a register */
int is_register(const char *str) {
    if (str[0] == 'r' && str[1] >= '0' && str[1] <= '7' && str[2] == '\0')
        return 1;
    return 0;
}

/* Get register number */
int get_register_num(const char *str) {
    if (is_register(str))
        return str[1] - '0';
    return -1;
}

/* Add symbol to table */
int add_symbol(const char *name, int address, SymbolAttribute attr) {
    if (symbol_count >= MAX_SYMBOLS) {
        fprintf(stderr, "Error: Symbol table overflow\n");
        return 0;
    }
    if (find_symbol(name) != NULL) {
        fprintf(stderr, "Error: Symbol '%s' already defined\n", name);
        error_found = 1;
        return 0;
    }
    strcpy(symbol_table[symbol_count].name, name);
    symbol_table[symbol_count].address = address;
    symbol_table[symbol_count].attribute = attr;
    symbol_table[symbol_count].is_entry = 0;
    symbol_count++;
    return 1;
}

/* Find symbol in table */
Symbol *find_symbol(const char *name) {
    int i;
    for (i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0)
            return &symbol_table[i];
    }
    return NULL;
}

/* Update data symbol addresses */
void update_data_symbols(int ic_final) {
    int i;
    for (i = 0; i < symbol_count; i++) {
        if (symbol_table[i].attribute == DATA_ATTR) {
            symbol_table[i].address += ic_final;
        }
    }
}

/* Find instruction by name */
Instruction *find_instruction(const char *name) {
    int i;
    for (i = 0; i < instruction_count; i++) {
        if (strcmp(instruction_table[i].name, name) == 0)
            return &instruction_table[i];
    }
    return NULL;
}

/* Check if string is valid number */
int is_valid_number(const char *str) {
    int i = 0;
    if (str[0] == '+' || str[0] == '-') i = 1;
    if (str[i] == '\0') return 0;
    for (; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) return 0;
    }
    return 1;
}

/* Parse number from string */
int parse_number(const char *str) {
    return atoi(str);
}

/* Open file with error checking */
FILE *open_file(const char *filename, const char *mode) {
    FILE *fp = fopen(filename, mode);
    if (!fp) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", filename);
        error_found = 1;
    }
    return fp;
}

/* Create filename with extension */
void create_filename(char *dest, const char *base, const char *ext) {
    strcpy(dest, base);
    strcat(dest, ext);
}

/* Report error */
void report_error(const char *msg, int line_num) {
    fprintf(stderr, "Error at line %d: %s\n", line_num, msg);
    error_found = 1;
}
