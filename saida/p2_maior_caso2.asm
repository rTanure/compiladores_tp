    LD   R1, #0
    ST   a, R1
    ST   b, R1
    ST   c, R1
    ST   maior, R1
; principal:
principal:
;     a = 9
    LD   R1, #9
;     b = 4
    LD   R2, #4
;     c = 9
;     t1 = a >= b
    LD   R3, #0
    SLT  R4, R1, R2
    SEQ  R4, R4, R3
;     ifFalse t1 goto L1
    ST   a, R1
    ST   b, R2
    ST   c, R1
    BEQZ R4, L1
;     maior = a
    LD   R1, a
;     goto L2
    ST   maior, R1
    BR   L2
; L1:
L1:
;     maior = b
    LD   R1, b
    ST   maior, R1
; L2:
L2:
;     t2 = c > maior
    LD   R1, c
    LD   R2, maior
    SLT  R1, R2, R1
;     ifFalse t2 goto L3
    BEQZ R1, L3
;     maior = c
    LD   R1, c
    ST   maior, R1
; L3:
L3:
;     return 
    HALT
