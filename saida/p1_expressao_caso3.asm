    LD   R1, #0
    ST   a, R1
    ST   b, R1
    ST   c, R1
    ST   d, R1
    ST   resultado, R1
; principal:
principal:
;     a = 1
    LD   R1, #1
;     b = 1
;     c = 0
    LD   R2, #0
;     d = 9
    LD   R3, #9
;     t1 = a + b
    ADD  R4, R1, R1
;     t2 = t1 * c
    MUL  R4, R4, R2
;     t3 = t2 - d
    SUB  R4, R4, R3
;     resultado = t3
;     return 
    ST   a, R1
    ST   b, R1
    ST   c, R2
    ST   d, R3
    ST   resultado, R4
    HALT
