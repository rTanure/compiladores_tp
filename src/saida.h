/* Declarações compartilhadas entre os módulos. */
#ifndef SAIDA_H
#define SAIDA_H

#include <stdio.h>

#define MAX_PARAMS   16
#define MAX_SIMBOLOS 1000
#define MAX_FUNCOES  200
#define MAX_QUADS    5000

typedef enum { T_ERRO, T_VOID, T_INT, T_FLOAT } Tipo;

typedef struct {
    char *nome;     /* nome no programa fonte                        */
    char *lugar;    /* nome único usado nas quádruplas e na memória  */
    Tipo  tipo;
    int   funcao;   /* índice da função dona, ou -1 se for global    */
    int   nivel;    /* nível de escopo; -1 depois que o escopo fecha */
} Simbolo;

typedef struct {
    char *nome;
    Tipo  retorno;
    int   nparams;
    Tipo  params[MAX_PARAMS];
    char *lugar_param[MAX_PARAMS];
} Funcao;

typedef struct {
    const char *op;
    char *arg1, *arg2, *result;
} Quadrupla;

extern Simbolo   simbolos[];
extern Funcao    funcoes[];
extern Quadrupla codigo[];
extern int       n_simbolos, n_funcoes, n_quads;

/* parser.y */
void    verifica_limite(int n, int maximo, const char *o_que);
int     eh_temporario(const char *nome);
Funcao *funcao_busca(const char *nome);

/* saida.c */
const char *tipo_nome(Tipo t);

void imprime_tabela_simbolos(FILE *out);
void imprime_quad(FILE *out, const Quadrupla *q);
void imprime_codigo(FILE *out);
void imprime_quadruplas(FILE *out);

#endif
