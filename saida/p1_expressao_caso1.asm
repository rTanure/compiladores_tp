    LD   R1, #0
    ST   a, R1
    ST   b, R1
    ST   c, R1
    ST   d, R1
    ST   resultado, R1
; principal:
principal:
;     a = 2
    LD   R1, #2
;     b = 3
    LD   R2, #3
;     c = 4
    LD   R3, #4
;     d = 5
    LD   R4, #5
;     t1 = a + b
    ADD  R5, R1, R2
;     t2 = t1 * c
    MUL  R5, R5, R3
;     t3 = t2 - d
    SUB  R5, R5, R4
;     resultado = t3
;     return 
    ST   a, R1
    ST   b, R2
    ST   c, R3
    ST   d, R4
    ST   resultado, R5
    HALT
