/* Código intermediário. */
#ifndef INTERMEDIARIO_H
#define INTERMEDIARIO_H

#define MAX_QUADS 5000

typedef struct {
    const char *op;
    char *arg1, *arg2, *result;
} Quadrupla;

extern Quadrupla codigo[];
extern int       n_quads;

int eh_temporario(const char *nome);
void emite_quad(const char *op, const char *arg1, const char *arg2, const char *result);
char *novo_temp(void);
char *novo_rotulo(void);

#endif
