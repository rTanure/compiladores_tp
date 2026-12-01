/* Somente impressão: nenhuma etapa da compilação é feita aqui. */
#include <string.h>
#include "saida.h"

const char *tipo_nome(Tipo t)
{
    switch (t) {
        case T_INT:   return "int";
        case T_FLOAT: return "float";
        case T_VOID:  return "void";
        default:      return "erro";
    }
}

void imprime_tabela_simbolos(FILE *out)
{
    fprintf(out, "Tabela de símbolos:\n");
    fprintf(out, "  %-20s %-8s %-20s %s\n", "Nome", "Tipo", "Escopo", "Memória");
    for (int i = 0; i < n_funcoes; i++)
        fprintf(out, "  %-20s %-8s %-20s %s\n", funcoes[i].nome,
                tipo_nome(funcoes[i].retorno), "função", "-");
    for (int i = 0; i < n_simbolos; i++) {
        const Simbolo *s = &simbolos[i];
        fprintf(out, "  %-20s %-8s %-20s %s\n", s->nome, tipo_nome(s->tipo),
                s->funcao < 0 ? "global" : funcoes[s->funcao].nome, s->lugar);
    }
}

void imprime_quad(FILE *out, const Quadrupla *q)
{
    if (!strcmp(q->op, "func") || !strcmp(q->op, "label"))
        fprintf(out, "%s:\n", q->result);
    else if (!strcmp(q->op, "goto"))
        fprintf(out, "    goto %s\n", q->result);
    else if (!strcmp(q->op, "ifFalse"))
        fprintf(out, "    ifFalse %s goto %s\n", q->arg1, q->result);
    else if (!strcmp(q->op, "param"))
        fprintf(out, "    param %s\n", q->arg1);
    else if (!strcmp(q->op, "return"))
        fprintf(out, "    return %s\n", q->arg1 ? q->arg1 : "");
    else if (!strcmp(q->op, "call") && q->result)
        fprintf(out, "    %s = call %s, %s\n", q->result, q->arg1, q->arg2);
    else if (!strcmp(q->op, "call"))
        fprintf(out, "    call %s, %s\n", q->arg1, q->arg2);
    else if (!strcmp(q->op, "="))
        fprintf(out, "    %s = %s\n", q->result, q->arg1);
    else if (q->arg2)
        fprintf(out, "    %s = %s %s %s\n", q->result, q->arg1, q->op, q->arg2);
    else
        fprintf(out, "    %s = %s %s\n", q->result, q->op, q->arg1);
}

void imprime_codigo(FILE *out)
{
    fprintf(out, "\nCódigo de três endereços:\n");
    for (int i = 0; i < n_quads; i++)
        imprime_quad(out, &codigo[i]);
}

void imprime_quadruplas(FILE *out)
{
    #define CAMPO(s) ((s) ? (s) : "-")
    fprintf(out, "\nQuádruplas:\n");
    fprintf(out, "%4s  %-11s %-20s %-12s %s\n", "Nº", "op", "arg1", "arg2", "result");
    for (int i = 0; i < n_quads; i++)
        fprintf(out, "%4d  %-11s %-20s %-12s %s\n", i, codigo[i].op,
                CAMPO(codigo[i].arg1), CAMPO(codigo[i].arg2), CAMPO(codigo[i].result));
    #undef CAMPO
}
