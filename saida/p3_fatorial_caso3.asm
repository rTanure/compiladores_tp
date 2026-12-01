    LD   R1, #0
    ST   n, R1
    ST   i, R1
    ST   resultado, R1
; principal:
principal:
;     n = 5
    LD   R1, #5
;     resultado = 1
    LD   R2, #1
;     i = 2
    LD   R3, #2
    ST   n, R1
    ST   resultado, R2
    ST   i, R3
; L1:
L1:
;     t1 = i <= n
    LD   R1, i
    LD   R2, n
    LD   R3, #0
    SLT  R1, R2, R1
    SEQ  R1, R1, R3
;     ifFalse t1 goto L2
    BEQZ R1, L2
;     t2 = resultado * i
    LD   R1, resultado
    LD   R2, i
    MUL  R1, R1, R2
;     resultado = t2
;     t3 = i + 1
    LD   R3, #1
    ADD  R2, R2, R3
;     i = t3
;     goto L1
    ST   resultado, R1
    ST   i, R2
    BR   L1
; L2:
L2:
;     return 
    HALT
