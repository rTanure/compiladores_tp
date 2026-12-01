/* Tabela de símbolos. */
#ifndef TABELA_H
#define TABELA_H

#define MAX_PARAMS   16
#define MAX_SIMBOLOS 1000
#define MAX_FUNCOES  200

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

extern Simbolo simbolos[];
extern Funcao  funcoes[];
extern int     n_simbolos, n_funcoes;
extern int     nivel_atual;    /* escopo aberto no momento (0 = global)  */
extern int     funcao_atual;   /* índice da função que está sendo lida   */
extern int     usa_float;      /* programas com float não geram Assembly */

Simbolo *simbolo_busca(const char *nome);
Simbolo *declara_variavel(const char *nome, Tipo tipo, int linha);
void escopo_sai(void);
Funcao *funcao_busca(const char *nome);

#endif
