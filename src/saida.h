/* Mensagens, utilitários e funções de impressão. */
#ifndef SAIDA_H
#define SAIDA_H

#include <stdio.h>
#include "tabela.h"
#include "intermediario.h"

extern int erros_lexicos, erros_sintaticos, erros_semanticos;

void  erro_semantico(int linha, const char *fmt, ...);
void  verifica_limite(int n, int maximo, const char *o_que);
char *formata(const char *fmt, ...);

const char *tipo_nome(Tipo t);

void imprime_tabela_simbolos(FILE *out);
void imprime_quad(FILE *out, const Quadrupla *q);
void imprime_codigo(FILE *out);
void imprime_quadruplas(FILE *out);

#endif
