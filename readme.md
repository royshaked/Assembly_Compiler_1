# ANSI C Assembler

A complete two-pass assembler implementation in ANSI C that processes assembly language files and generates machine code.

## Features

- **Macro expansion** (pre-assembler phase)
- **Two-pass assembly** (symbol table creation and code generation)
- **Multiple addressing modes** (immediate, direct, relative, register)
- **Data directives** (.data, .string, .entry, .extern)
- **Comprehensive error handling**
- **Modular architecture**

## Project Structure

```
assembler/
├── globals.h          # Global constants and structures
├── utils.h/c          # Utility functions
├── pre_assembler.c    # Macro expansion phase
├── first_pass.c       # Symbol table creation
├── second_pass.c      # Code generation
├── main.c             # Main program flow
└── makefile           # Build configuration
```

## Compilation

```bash
make
```

This will create the `assembler` executable using:
```bash
gcc -Wall -ansi -pedantic -o assembler source_files.c
```

## Usage

```bash
./assembler file1 file2 file3
```

**Note:** Provide file names WITHOUT the `.as` extension.

## Input/Output Files

### Input
- `.as` - Assembly source file

### Output
- `.am` - Macro-expanded source (intermediate)
- `.ob` - Object file (machine code)
- `.ent` - Entry points (exported symbols)
- `.ext` - External references

## Assembly Language Syntax

### Instructions

| Instruction | Opcode | Funct | Operands |
|------------|--------|-------|----------|
| mov        | 0      | -     | 2        |
| cmp        | 1      | -     | 2        |
| add        | 2      | 10    | 2        |
| sub        | 2      | 11    | 2        |
| lea        | 4      | -     | 2        |
| clr        | 5      | 10    | 1        |
| not        | 5      | 11    | 1        |
| inc        | 5      | 12    | 1        |
| dec        | 5      | 13    | 1        |
| jmp        | 9      | 10    | 1        |
| bne        | 9      | 11    | 1        |
| jsr        | 9      | 12    | 1        |
| red        | 12     | -     | 1        |
| prn        | 13     | -     | 1        |
| rts        | 14     | -     | 0        |
| stop       | 15     | -     | 0        |

### Addressing Modes

0. **Immediate:** `#-5` (constant value)
1. **Direct:** `LABEL` (memory address)
2. **Relative:** `%LABEL` (relative address for jumps)
3. **Register Direct:** `r0`-`r7` (registers)

### Directives

- `.data 6, -9, 15` - Define integer data
- `.string "hello"` - Define string data
- `.entry LABEL` - Export symbol
- `.extern LABEL` - Import symbol

### Macros

```assembly
mcro MACRO_NAME
    mov r1, r2
    add r3, r4
mcroend
```

## Example Assembly File

```assembly
; Example program
.entry START
.extern PRINT

mcro m_add
    add r1, r2
mcroend

START: mov #5, r1
       mov #10, r2
       m_add
       jmp END

LOOP:  inc r1
       cmp r1, #20
       bne %LOOP

END:   stop

.data 6, -9, 15
.string "Hello"
```

## Error Handling

The assembler detects:
- Invalid instruction names
- Undefined labels
- Invalid addressing modes
- Syntax errors
- Duplicate symbol definitions
- Invalid macro definitions

Errors prevent output file generation.

## Memory Model

- **Memory size:** 4096 words (12-bit each)
- **Code starts at:** address 100
- **Data follows code**
- **Number system:** 2's complement

## Encoding

Each word in the `.ob` file includes an attribute:
- **A (Absolute):** Fixed value
- **R (Relocatable):** Relative to program start
- **E (External):** External symbol reference

## Clean Build

```bash
make clean
```

Removes all object files, executables, and generated assembly files.

## Testing

Create a test file `test.as` and run:
```bash
./assembler test
```

Check the generated files:
- `test.am` - Expanded source
- `test.ob` - Machine code
- `test.ent` - Exported symbols (if any)
- `test.ext` - External references (if any)
