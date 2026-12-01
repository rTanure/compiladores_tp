    LD   R1, #0
    ST   a, R1
    ST   b, R1
    ST   c, R1
    ST   d, R1
    ST   resultado, R1
; principal:
principal:
;     a = 0
    LD   R1, #0
;     b = 0
;     c = 7
    LD   R2, #7
;     d = 0
;     t1 = a + b
    ADD  R3, R1, R1
;     t2 = t1 * c
    MUL  R3, R3, R2
;     t3 = t2 - d
    SUB  R3, R3, R1
;     resultado = t3
;     return 
    ST   a, R1
    ST   b, R1
    ST   c, R2
    ST   d, R1
    ST   resultado, R3
    HALT
