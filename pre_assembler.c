#include "globals.h"
#include "utils.h"

static Macro macros[100];
static int macro_count = 0;

/* Find macro by name */
static Macro *find_macro(const char *name) {
    int i;
    for (i = 0; i < macro_count; i++) {
        if (strcmp(macros[i].name, name) == 0)
            return &macros[i];
    }
    return NULL;
}

/* Process macros and create .am file */
int pre_assemble(const char *input_filename, const char *output_filename) {
    FILE *input, *output;
    char line[MAX_LINE_LENGTH];
    char *trimmed;
    int in_macro = 0;
    Macro *current_macro = NULL;
    int i, j;

    input = open_file(input_filename, "r");
    if (!input) return 0;

    output = open_file(output_filename, "w");
    if (!output) {
        fclose(input);
        return 0;
    }

    while (fgets(line, MAX_LINE_LENGTH, input)) {
        /* Remove newline */
        line[strcspn(line, "\n")] = 0;
        trimmed = trim(line);

        /* Skip empty lines and comments */
        if (is_empty_or_comment(trimmed)) {
            if (!in_macro)
                fprintf(output, "%s\n", line);
            continue;
        }

        /* Check for macro definition start */
        if (strncmp(trimmed, "mcro ", 5) == 0) {
            char macro_name[MAX_MACRO_NAME + 1];
            char *name_start = trimmed + 5;
            name_start = trim(name_start);
            
            if (strlen(name_start) > MAX_MACRO_NAME) {
                fprintf(stderr, "Error: Macro name too long\n");
                fclose(input);
                fclose(output);
                return 0;
            }

            strcpy(macro_name, name_start);
            
            if (macro_count >= 100) {
                fprintf(stderr, "Error: Too many macros\n");
                fclose(input);
                fclose(output);
                return 0;
            }

            strcpy(macros[macro_count].name, macro_name);
            macros[macro_count].line_count = 0;
            current_macro = &macros[macro_count];
            macro_count++;
            in_macro = 1;
            continue;
        }

        /* Check for macro definition end */
        if (strcmp(trimmed, "mcroend") == 0) {
            in_macro = 0;
            current_macro = NULL;
            continue;
        }

        /* Inside macro definition */
        if (in_macro) {
            if (current_macro->line_count >= MAX_MACRO_LINES) {
                fprintf(stderr, "Error: Macro too large\n");
                fclose(input);
                fclose(output);
                return 0;
            }
            current_macro->lines[current_macro->line_count] = 
                (char *)malloc(strlen(line) + 1);
            strcpy(current_macro->lines[current_macro->line_count], line);
            current_macro->line_count++;
            continue;
        }

        /* Check for macro invocation */
        {
            Macro *m = find_macro(trimmed);
            if (m != NULL) {
                for (i = 0; i < m->line_count; i++) {
                    fprintf(output, "%s\n", m->lines[i]);
                }
                continue;
            }
        }

        /* Regular line */
        fprintf(output, "%s\n", line);
    }

    fclose(input);
    fclose(output);

    /* Free macro memory */
    for (i = 0; i < macro_count; i++) {
        for (j = 0; j < macros[i].line_count; j++) {
            free(macros[i].lines[j]);
        }
    }

    return 1;
}
