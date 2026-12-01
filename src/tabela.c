/* Tabela de símbolos: variáveis, funções e escopos. */
#include <string.h>
#include "saida.h"

Simbolo simbolos[MAX_SIMBOLOS];
Funcao  funcoes[MAX_FUNCOES];
int     n_simbolos, n_funcoes;
int     nivel_atual;
int     funcao_atual = -1;
int     usa_float = 0;

Simbolo *simbolo_busca(const char *nome)
{
    for (int i = n_simbolos - 1; i >= 0; i--)
        if (simbolos[i].nivel >= 0 && !strcmp(simbolos[i].nome, nome))
            return &simbolos[i];
    return NULL;
}

/* Um nome de memória não pode repetir outro, nem parecer registrador ou temporário. */
static int lugar_disponivel(const char *lugar)
{
    if ((lugar[0] == 'r' || lugar[0] == 'R') && lugar[1] >= '0' && lugar[1] <= '7' && !lugar[2])
        return 0;
    if (eh_temporario(lugar))
        return 0;
    for (int i = 0; i < n_simbolos; i++)
        if (!strcmp(simbolos[i].lugar, lugar))
            return 0;
    return 1;
}

Simbolo *declara_variavel(const char *nome, Tipo tipo, int linha)
{
    const Simbolo *anterior = simbolo_busca(nome);
    if (anterior && anterior->nivel == nivel_atual) {
        erro_semantico(linha, "variável '%s' já declarada neste escopo", nome);
        return NULL;
    }
    verifica_limite(n_simbolos, MAX_SIMBOLOS, "variáveis");

    char *lugar = strdup(nome);
    for (int k = 2; !lugar_disponivel(lugar); k++)
        lugar = formata("%s_%d", nome, k);

    if (tipo == T_FLOAT)
        usa_float = 1;
    simbolos[n_simbolos] = (Simbolo){ strdup(nome), lugar, tipo,
                                      nivel_atual ? funcao_atual : -1, nivel_atual };
    return &simbolos[n_simbolos++];
}

void escopo_sai(void)
{
    for (int i = 0; i < n_simbolos; i++)
        if (simbolos[i].nivel == nivel_atual)
            simbolos[i].nivel = -1;
    nivel_atual--;
}

Funcao *funcao_busca(const char *nome)
{
    for (int i = 0; i < n_funcoes; i++)
        if (!strcmp(funcoes[i].nome, nome))
            return &funcoes[i];
    return NULL;
}
