#include "globals.h"
#include "utils.h"

/* External functions */
int pre_assemble(const char *input_filename, const char *output_filename);
int first_pass(const char *filename);
int second_pass(const char *filename);

/* Global variables definition */
Instruction instruction_table[] = {
    {"mov", 0, 0, 2},
    {"cmp", 1, 0, 2},
    {"add", 2, 10, 2},
    {"sub", 2, 11, 2},
    {"lea", 4, 0, 2},
    {"clr", 5, 10, 1},
    {"not", 5, 11, 1},
    {"inc", 5, 12, 1},
    {"dec", 5, 13, 1},
    {"jmp", 9, 10, 1},
    {"bne", 9, 11, 1},
    {"jsr", 9, 12, 1},
    {"red", 12, 0, 1},
    {"prn", 13, 0, 1},
    {"rts", 14, 0, 0},
    {"stop", 15, 0, 0}
};

int instruction_count = 16;
Symbol symbol_table[MAX_SYMBOLS];
int symbol_count = 0;
MemoryWord code_image[MEMORY_SIZE];
MemoryWord data_image[MEMORY_SIZE];
int IC = INITIAL_IC;
int DC = 0;
int error_found = 0;
ExternalRef external_refs[MAX_EXTERNALS];
int external_ref_count = 0;

/* Write output files */
static void write_output_files(const char *base_name) {
    char filename[256];
    FILE *fp;
    int i;
    int code_size = IC - INITIAL_IC;
    int data_size = DC;

    /* Write .ob file */
    create_filename(filename, base_name, ".ob");
    fp = open_file(filename, "w");
    if (!fp) return;

    fprintf(fp, "%d %d\n", code_size, data_size);

    /* Write code */
    for (i = 0; i < code_size; i++) {
        fprintf(fp, "%04d %03X %c\n", 
                INITIAL_IC + i,
                code_image[INITIAL_IC + i].value,
                code_image[INITIAL_IC + i].attribute);
    }

    /* Write data */
    for (i = 0; i < data_size; i++) {
        fprintf(fp, "%04d %03X %c\n",
                IC + i,
                data_image[i].value,
                data_image[i].attribute);
    }

    fclose(fp);

    /* Write .ent file if there are entries */
    {
        int has_entries = 0;
        for (i = 0; i < symbol_count; i++) {
            if (symbol_table[i].is_entry) {
                has_entries = 1;
                break;
            }
        }

        if (has_entries) {
            create_filename(filename, base_name, ".ent");
            fp = open_file(filename, "w");
            if (!fp) return;

            for (i = 0; i < symbol_count; i++) {
                if (symbol_table[i].is_entry) {
                    fprintf(fp, "%s %d\n", 
                            symbol_table[i].name,
                            symbol_table[i].address);
                }
            }
            fclose(fp);
        }
    }

    /* Write .ext file if there are externals */
    if (external_ref_count > 0) {
        create_filename(filename, base_name, ".ext");
        fp = open_file(filename, "w");
        if (!fp) return;

        for (i = 0; i < external_ref_count; i++) {
            fprintf(fp, "%s %d\n",
                    external_refs[i].name,
                    external_refs[i].address);
        }
        fclose(fp);
    }
}

/* Process single file */
static void process_file(const char *base_name) {
    char as_file[256], am_file[256];

    create_filename(as_file, base_name, ".as");
    create_filename(am_file, base_name, ".am");

    printf("Processing %s...\n", base_name);

    /* Phase 1: Pre-assembler */
    if (!pre_assemble(as_file, am_file)) {
        fprintf(stderr, "Pre-assembly failed for %s\n", base_name);
        return;
    }

    /* Phase 2: First pass */
    if (!first_pass(am_file)) {
        fprintf(stderr, "First pass failed for %s\n", base_name);
        return;
    }

    /* Phase 3: Second pass */
    if (!second_pass(am_file)) {
        fprintf(stderr, "Second pass failed for %s\n", base_name);
        return;
    }

    /* Write output files */
    if (!error_found) {
        write_output_files(base_name);
        printf("Successfully assembled %s\n", base_name);
    } else {
        fprintf(stderr, "Errors found in %s - no output files generated\n", 
                base_name);
    }
}

int main(int argc, char *argv[]) {
    int i;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> <file2> ...\n", argv[0]);
        fprintf(stderr, "Note: File names should be without .as extension\n");
        return 1;
    }

    for (i = 1; i < argc; i++) {
        process_file(argv[i]);
    }

    return 0;
}
    