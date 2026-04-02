#include "globals.h"
#include "utils.h"

static int current_IC;

/* Encode operand */
static int encode_operand(char *operand, int is_dest, int *words_added) {
    Symbol *sym;
    int reg_num;
    
    operand = trim(operand);
    *words_added = 0;

    /* Immediate */
    if (operand[0] == '#') {
        int val = parse_number(operand + 1);
        code_image[current_IC].value = val & 0xFFF;
        code_image[current_IC].attribute = ABSOLUTE;
        current_IC++;
        *words_added = 1;
        return IMMEDIATE;
    }
    
    /* Relative */
    if (operand[0] == '%') {
        sym = find_symbol(operand + 1);
        if (sym) {
            int distance = sym->address - current_IC;
            code_image[current_IC].value = distance & 0xFFF;
            code_image[current_IC].attribute = RELOCATABLE;
        } else {
            code_image[current_IC].value = 0;
            code_image[current_IC].attribute = ABSOLUTE;
            error_found = 1;
        }
        current_IC++;
        *words_added = 1;
        return RELATIVE;
    }
    
    /* Register */
    reg_num = get_register_num(operand);
    if (reg_num >= 0) {
        return REGISTER_DIRECT;
    }
    
    /* Direct (label) */
    sym = find_symbol(operand);
    if (sym) {
        if (sym->attribute == EXTERNAL_ATTR) {
            code_image[current_IC].value = 0;
            code_image[current_IC].attribute = EXTERNAL;
            
            /* Record external reference */
            if (external_ref_count < MAX_EXTERNALS) {
                strcpy(external_refs[external_ref_count].name, operand);
                external_refs[external_ref_count].address = current_IC;
                external_ref_count++;
            }
        } else {
            code_image[current_IC].value = sym->address & 0xFFF;
            code_image[current_IC].attribute = RELOCATABLE;
        }
    } else {
        code_image[current_IC].value = 0;
        code_image[current_IC].attribute = ABSOLUTE;
        error_found = 1;
    }
    current_IC++;
    *words_added = 1;
    return DIRECT;
}

/* Encode instruction */
static void encode_instruction(Instruction *inst, char *operands) {
    char ops_copy[MAX_LINE_LENGTH];
    char *src_op = NULL, *dst_op = NULL;
    int src_mode = -1, dst_mode = -1;
    int first_word = 0;
    int words1, words2;

    strcpy(ops_copy, operands);

    /* Parse operands */
    if (inst->operands == 2) {
        src_op = strtok(ops_copy, ",");
        dst_op = strtok(NULL, ",");
        if (src_op) src_op = trim(src_op);
        if (dst_op) dst_op = trim(dst_op);
    } else if (inst->operands == 1) {
        dst_op = trim(ops_copy);
    }

    /* Build first word */
    first_word = (inst->opcode << 8) | (inst->funct << 4);

    /* Encode operands and get modes */
    if (src_op) {
        if (src_op[0] == '#') src_mode = IMMEDIATE;
        else if (src_op[0] == '%') src_mode = RELATIVE;
        else if (is_register(src_op)) src_mode = REGISTER_DIRECT;
        else src_mode = DIRECT;
        first_word |= (src_mode << 2);
    }

    if (dst_op) {
        if (dst_op[0] == '#') dst_mode = IMMEDIATE;
        else if (dst_op[0] == '%') dst_mode = RELATIVE;
        else if (is_register(dst_op)) dst_mode = REGISTER_DIRECT;
        else dst_mode = DIRECT;
        first_word |= dst_mode;
    }

    /* Write first word */
    code_image[current_IC].value = first_word & 0xFFF;
    code_image[current_IC].attribute = ABSOLUTE;
    current_IC++;

    /* Handle register optimization */
    if (src_mode == REGISTER_DIRECT && dst_mode == REGISTER_DIRECT) {
        int src_reg = get_register_num(src_op);
        int dst_reg = get_register_num(dst_op);
        code_image[current_IC].value = (src_reg << 6) | dst_reg;
        code_image[current_IC].attribute = ABSOLUTE;
        current_IC++;
    } else {
        /* Encode source operand */
        if (src_op) {
            if (src_mode == REGISTER_DIRECT) {
                int reg = get_register_num(src_op);
                code_image[current_IC].value = reg << 6;
                code_image[current_IC].attribute = ABSOLUTE;
                current_IC++;
            } else {
                encode_operand(src_op, 0, &words1);
            }
        }

        /* Encode destination operand */
        if (dst_op) {
            if (dst_mode == REGISTER_DIRECT) {
                int reg = get_register_num(dst_op);
                code_image[current_IC].value = reg;
                code_image[current_IC].attribute = ABSOLUTE;
                current_IC++;
            } else {
                encode_operand(dst_op, 1, &words2);
            }
        }
    }
}

/* Second pass main function */
int second_pass(const char *filename) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char label[MAX_LABEL_LENGTH + 1];
    int line_num = 0;

    current_IC = INITIAL_IC;
    external_ref_count = 0;

    fp = open_file(filename, "r");
    if (!fp) return 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        char *rest, *token;
        Instruction *inst;
        
        line_num++;
        line[strcspn(line, "\n")] = 0;
        
        if (is_empty_or_comment(line)) continue;

        rest = extract_label(line, label);
        rest = trim(rest);

        /* Handle .entry */
        if (strncmp(rest, ".entry", 6) == 0) {
            char *entry_label = rest + 6;
            Symbol *sym;
            entry_label = trim(entry_label);
            entry_label = strtok(entry_label, " \t\n");
            if (entry_label) {
                sym = find_symbol(entry_label);
                if (sym) {
                    sym->is_entry = 1;
                } else {
                    report_error("Entry label not found", line_num);
                }
            }
            continue;
        }

        /* Skip other directives */
        if (rest[0] == '.') continue;

        /* Process instruction */
        token = strtok(rest, " \t");
        if (!token) continue;

        inst = find_instruction(token);
        if (inst) {
            char *operands = strtok(NULL, "");
            if (!operands) operands = "";
            encode_instruction(inst, operands);
        }
    }

    fclose(fp);
    return !error_found;
}
