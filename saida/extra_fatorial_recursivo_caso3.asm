    LD   R1, #0
    ST   n, R1
    ST   numero, R1
    ST   resultado, R1
    BR   principal
; calcularFatorial:
calcularFatorial:
;     t1 = n <= 1
    LD   R1, n
    LD   R2, #1
    LD   R3, #0
    SLT  R1, R2, R1
    SEQ  R1, R1, R3
;     ifFalse t1 goto L1
    BEQZ R1, L1
;     return 1
    LD   R0, #1
    RET
; L1:
L1:
;     t2 = n - 1
    LD   R1, n
    LD   R2, #1
    SUB  R2, R1, R2
;     param t2
;     t3 = call calcularFatorial, 1
    LD   R0, n
    PUSH R0
    PUSH R2
    POP  R0
    ST   n, R0
    CALL calcularFatorial
    POP  R1
    ST   n, R1
    MOV  R1, R0
;     t4 = n * t3
    LD   R2, n
    MUL  R2, R2, R1
;     return t4
    LD   R0, R2
    RET
; principal:
principal:
;     numero = 4
    LD   R1, #4
;     param numero
;     t5 = call calcularFatorial, 1
    ST   numero, R1
    PUSH R1
    POP  R0
    ST   n, R0
    CALL calcularFatorial
    MOV  R1, R0
;     resultado = t5
;     return 
    ST   resultado, R1
    HALT
