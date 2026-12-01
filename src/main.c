/* Programa principal: executa as etapas e grava os arquivos de saída. */
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "parser.tab.h"
#include "saida.h"
#include "assembly.h"

extern FILE *yyin;

static FILE *abre_saida(const char *caminho)
{
    FILE *f = fopen(caminho, "w");
    if (!f) {
        perror(caminho);
        exit(1);
    }
    return f;
}

/* Uso: compilador [programa [pasta_de_saida]] */
int main(int argc, char **argv)
{
    char base[256] = "programa";
    const char *pasta = argc > 2 ? argv[2] : "saida";

    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror(argv[1]);
            return 1;
        }
        const char *barra = strrchr(argv[1], '/');
        snprintf(base, sizeof base, "%s", barra ? barra + 1 : argv[1]);
        char *ponto = strrchr(base, '.');
        if (ponto && ponto != base)
            *ponto = '\0';
    }

    /* apaga saídas antigas para nunca sobrar código de uma compilação anterior */
    char *arq_ci  = formata("%s/%s.ci", pasta, base);
    char *arq_asm = formata("%s/%s.asm", pasta, base);
    remove(arq_ci);
    remove(arq_asm);

    yyparse();

    if (!funcao_busca("principal") && erros_sintaticos == 0)
        erro_semantico(0, "função 'principal' não definida");

    int total = erros_lexicos + erros_sintaticos + erros_semanticos;
    printf("Análise léxica:     %d erro(s)\n", erros_lexicos);
    printf("Análise sintática:  %d erro(s)\n", erros_sintaticos);
    if (erros_lexicos + erros_sintaticos > 0)
        printf("Análise semântica:  não executada (corrija os erros acima)\n");
    else
        printf("Análise semântica:  %d erro(s)\n", erros_semanticos);

    if (total > 0) {
        printf("Compilação interrompida: nenhum código foi gerado.\n");
        return 1;
    }
    printf("Programa reconhecido com sucesso.\n\n");

    mkdir(pasta, 0777);
    FILE *ci = abre_saida(arq_ci);
    imprime_tabela_simbolos(ci);
    imprime_codigo(ci);
    imprime_quadruplas(ci);
    fclose(ci);
    printf("Código intermediário: %s\n", arq_ci);
    fflush(stdout);

    if (usa_float) {
        fprintf(stderr, "Código-alvo não gerado: a máquina hipotética não suporta float.\n");
        return 1;
    }
    FILE *alvo = abre_saida(arq_asm);
    gera_codigo_alvo(alvo);
    fclose(alvo);
    printf("Código-alvo:          %s\n", arq_asm);
    return 0;
}
