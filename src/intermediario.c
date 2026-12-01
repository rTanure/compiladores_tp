/* Código intermediário: quádruplas, temporários e rótulos. */
#include <string.h>
#include "saida.h"

Quadrupla codigo[MAX_QUADS];
int       n_quads;

/* Temporários têm o formato t1, t2, ... */
int eh_temporario(const char *nome)
{
    if (nome[0] != 't' || !nome[1])
        return 0;
    return strspn(nome + 1, "0123456789") == strlen(nome + 1);
}

void emite_quad(const char *op, const char *arg1, const char *arg2, const char *result)
{
    verifica_limite(n_quads, MAX_QUADS, "quádruplas");
    codigo[n_quads++] = (Quadrupla){ op,
                                     arg1 ? strdup(arg1) : NULL,
                                     arg2 ? strdup(arg2) : NULL,
                                     result ? strdup(result) : NULL };
}

char *novo_temp(void)
{
    static int n = 0;
    return formata("t%d", ++n);
}

char *novo_rotulo(void)
{
    static int n = 0;
    return formata("L%d", ++n);
}
