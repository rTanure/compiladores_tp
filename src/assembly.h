/* Definições da geração de código-alvo. */
#ifndef ASSEMBLY_H
#define ASSEMBLY_H

#include "saida.h"

#define NREG     8
#define MAX_DESC (3 * MAX_QUADS)
#define BIT(r)   (1 << (r))

typedef struct {
    const char *nome;
    int reg;            /* -1 se não está em registrador */
    int na_memoria;     /* 1 se a memória está atualizada */
} Descritor;

void gera_codigo_alvo(FILE *saida);

#endif
