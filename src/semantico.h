/* Ações semânticas usadas pela gramática. */
#ifndef SEMANTICO_H
#define SEMANTICO_H

#include "tabela.h"

typedef struct {
    char *place;
    Tipo  tipo;
} Expr;

typedef struct {
    char *place[MAX_PARAMS];
    Tipo  tipo[MAX_PARAMS];
    int   n;
} Args;

typedef enum { ARITMETICA, RESTO, RELACIONAL, LOGICA } Categoria;

Expr expr_nova(char *place, Tipo tipo);
Expr expr_erro(void);
Expr literal_int(char *texto, int linha);
Expr usa_variavel(const char *nome, int linha);
Expr binaria(const char *op, Categoria cat, Expr a, Expr b, int linha);
Expr unaria(const char *op, Expr e, int linha);
void atribui(const char *nome, Expr e, int linha);
void retorna(int tem_valor, Expr e, int linha);
Args *args_novo(void);
Args *args_add(Args *a, Expr e);
Expr chama(const char *nome, Args *a, int linha);
void adiciona_parametro(Tipo tipo, const char *nome, int linha);
void inicia_funcao(const char *nome, Tipo retorno, int linha);
void finaliza_funcao(void);

#endif
