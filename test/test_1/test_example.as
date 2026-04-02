; Test assembly file demonstrating all features

.entry START
.entry LOOP
.extern EXTERNAL_FUNC

; Macro definition
mcro m_increment
    inc r1
    inc r2
mcroend

; Another macro
mcro m_print
    mov r3, r4
    prn r4
mcroend

; Code section
START:  mov #-5, r1
        mov #10, r2
        add r1, r2
        
        ; Use macro
        m_increment
        
        lea STR, r3
        jsr EXTERNAL_FUNC

LOOP:   cmp r1, #20
        bne %LOOP
        
        ; Use another macro
        m_print
        
        clr r1
        not r2
        inc r3
        dec r4
        
        jmp %END

CHECK:  cmp r5, r6
        mov r7, r0
        sub r2, r1

END:    stop

; Data section
.data 6, -9, 15, 0
STR: .string "Hello World"
NUM: .data 42, -17, 100
