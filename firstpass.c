#include "globals.h"
#include "utils.h"

/* Calculate instruction length */
static int calc_instruction_length(Instruction *inst, char *operands) {
    char *src_op = NULL, *dst_op = NULL;
    char ops_copy[MAX_LINE_LENGTH];
    int length = 1; /* First word */
    int src_mode = -1, dst_mode = -1;

    strcpy(ops_copy, operands);

    if (inst->operands == 2) {
        src_op = strtok(ops_copy, ",");
        dst_op = strtok(NULL, ",");
        if (src_op) src_op = trim(src_op);
        if (dst_op) dst_op = trim(dst_op);
    } else if (inst->operands == 1) {
        dst_op = trim(ops_copy);
    }

    /* Determine addressing modes */
    if (src_op) {
        if (src_op[0] == '#') src_mode = IMMEDIATE;
        else if (src_op[0] == '%') src_mode = RELATIVE;
        else if (is_register(src_op)) src_mode = REGISTER_DIRECT;
        else src_mode = DIRECT;
    }

    if (dst_op) {
        if (dst_op[0] == '#') dst_mode = IMMEDIATE;
        else if (dst_op[0] == '%') dst_mode = RELATIVE;
        else if (is_register(dst_op)) dst_mode = REGISTER_DIRECT;
        else dst_mode = DIRECT;
    }

    /* Calculate extra words */
    if (src_mode == REGISTER_DIRECT && dst_mode == REGISTER_DIRECT) {
        length += 1; /* Both in one word */
    } else {
        if (src_mode >= 0 && src_mode != REGISTER_DIRECT) length += 1;
        else if (src_mode == REGISTER_DIRECT) length += 1;
        
        if (dst_mode >= 0 && dst_mode != REGISTER_DIRECT) length += 1;
        else if (dst_mode == REGISTER_DIRECT && src_mode != REGISTER_DIRECT) length += 1;
    }

    return length;
}

/* Process .data directive */
static void process_data(char *params, int line_num) {
    char *token = strtok(params, ",");
    while (token) {
        token = trim(token);
        if (is_valid_number(token)) {
            data_image[DC].value = parse_number(token) & 0xFFF;
            data_image[DC].attribute = ABSOLUTE;
            DC++;
        } else {
            report_error("Invalid number in .data", line_num);
        }
        token = strtok(NULL, ",");
    }
}

/* Process .string directive */
static void process_string(char *params, int line_num) {
    char *start, *end;
    params = trim(params);
    
    if (params[0] != '"') {
        report_error("String must start with quote", line_num);
        return;
    }
    
    start = params + 1;
    end = strchr(start, '"');
    
    if (!end) {
        report_error("String must end with quote", line_num);
        return;
    }
    
    *end = '\0';
    
    while (*start) {
        data_image[DC].value = (unsigned char)*start;
        data_image[DC].attribute = ABSOLUTE;
        DC++;
        start++;
    }
    
    /* Null terminator */
    data_image[DC].value = 0;
    data_image[DC].attribute = ABSOLUTE;
    DC++;
}

/* First pass main function */
int first_pass(const char *filename) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char label[MAX_LABEL_LENGTH + 1];
    int line_num = 0;

    IC = INITIAL_IC;
    DC = 0;
    symbol_count = 0;
    error_found = 0;

    fp = open_file(filename, "r");
    if (!fp) return 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        char *rest, *trimmed, *token;
        Instruction *inst;
        
        line_num++;
        line[strcspn(line, "\n")] = 0;
        
        if (is_empty_or_comment(line)) continue;

        /* Extract label if exists */
        rest = extract_label(line, label);
        rest = trim(rest);

        /* Check for directives */
        if (rest[0] == '.') {
            token = strtok(rest, " \t");
            
            if (strcmp(token, ".data") == 0) {
                if (label[0] != '\0') {
                    add_symbol(label, DC, DATA_ATTR);
                }
                process_data(strtok(NULL, ""), line_num);
            }
            else if (strcmp(token, ".string") == 0) {
                if (label[0] != '\0') {
                    add_symbol(label, DC, DATA_ATTR);
                }
                process_string(strtok(NULL, ""), line_num);
            }
            else if (strcmp(token, ".extern") == 0) {
                char *extern_label = strtok(NULL, " \t\n");
                if (extern_label) {
                    extern_label = trim(extern_label);
                    add_symbol(extern_label, 0, EXTERNAL_ATTR);
                }
            }
            else if (strcmp(token, ".entry") == 0) {
                /* Will handle in second pass */
            }
            else {
                report_error("Unknown directive", line_num);
            }
            continue;
        }

        /* Must be instruction */
        token = strtok(rest, " \t");
        if (!token) continue;

        inst = find_instruction(token);
        if (inst) {
            char *operands = strtok(NULL, "");
            int length;
            
            if (label[0] != '\0') {
                add_symbol(label, IC, CODE_ATTR);
            }

            if (!operands) operands = "";
            length = calc_instruction_length(inst, operands);
            IC += length;
        } else {
            report_error("Unknown instruction", line_num);
        }
    }

    fclose(fp);

    /* Update data symbol addresses */
    update_data_symbols(IC);

    return !error_found;
}
