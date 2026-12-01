/* Ações semânticas: verificação de tipos e geração do código de três endereços. */
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "semantico.h"
#include "saida.h"

static Tipo  params_tipo[MAX_PARAMS];
static char *params_nome[MAX_PARAMS];
static int   n_params;

static int tipo_compativel(Tipo destino, Tipo origem)
{
    return destino == origem || (destino == T_FLOAT && origem == T_INT);
}

Expr expr_nova(char *place, Tipo tipo)
{
    Expr e = { place, tipo };
    return e;
}

Expr expr_erro(void)
{
    return expr_nova("?", T_ERRO);
}

Expr literal_int(char *texto, int linha)
{
    if (strtoll(texto, NULL, 10) > 2147483647LL) {
        erro_semantico(linha, "inteiro '%s' não cabe em 32 bits", texto);
        return expr_erro();
    }
    return expr_nova(texto, T_INT);
}

static Expr converte(Expr e, Tipo alvo)
{
    if (e.tipo != T_INT || alvo != T_FLOAT)
        return e;
    char *t = novo_temp();
    emite_quad("inttofloat", e.place, NULL, t);
    return expr_nova(t, T_FLOAT);
}

Expr usa_variavel(const char *nome, int linha)
{
    const Simbolo *s = simbolo_busca(nome);
    if (!s) {
        erro_semantico(linha, "variável '%s' usada sem declaração", nome);
        return expr_erro();
    }
    return expr_nova(s->lugar, s->tipo);
}

Expr binaria(const char *op, Categoria cat, Expr a, Expr b, int linha)
{
    if (a.tipo == T_ERRO || b.tipo == T_ERRO)
        return expr_erro();

    if ((cat == LOGICA || cat == RESTO) && (a.tipo != T_INT || b.tipo != T_INT)) {
        erro_semantico(linha, "operador '%s' exige operandos int, mas recebeu %s e %s",
                       op, tipo_nome(a.tipo), tipo_nome(b.tipo));
        return expr_erro();
    }

    Tipo alvo = (a.tipo == T_FLOAT || b.tipo == T_FLOAT) ? T_FLOAT : T_INT;
    a = converte(a, alvo);
    b = converte(b, alvo);

    char *t = novo_temp();
    emite_quad(op, a.place, b.place, t);
    return expr_nova(t, (cat == RELACIONAL || cat == LOGICA) ? T_INT : alvo);
}

Expr unaria(const char *op, Expr e, int linha)
{
    if (e.tipo == T_ERRO)
        return e;
    if (op[0] == '!' && e.tipo != T_INT) {
        erro_semantico(linha, "operador '!' exige operando int, mas recebeu %s", tipo_nome(e.tipo));
        return expr_erro();
    }
    char *t = novo_temp();
    emite_quad(op, e.place, NULL, t);
    return expr_nova(t, e.tipo);
}

void atribui(const char *nome, Expr e, int linha)
{
    const Simbolo *s = simbolo_busca(nome);
    if (!s) {
        erro_semantico(linha, "variável '%s' usada sem declaração", nome);
        return;
    }
    if (e.tipo == T_ERRO)
        return;
    if (!tipo_compativel(s->tipo, e.tipo)) {
        erro_semantico(linha, "não é possível atribuir %s à variável '%s' do tipo %s",
                       tipo_nome(e.tipo), nome, tipo_nome(s->tipo));
        return;
    }
    e = converte(e, s->tipo);
    emite_quad("=", e.place, NULL, s->lugar);
}

void retorna(int tem_valor, Expr e, int linha)
{
    Tipo esperado = funcoes[funcao_atual].retorno;

    if (esperado == T_VOID && tem_valor) {
        erro_semantico(linha, "função void não pode retornar valor");
    } else if (esperado != T_VOID && !tem_valor) {
        erro_semantico(linha, "função deve retornar um valor %s", tipo_nome(esperado));
    } else if (tem_valor && e.tipo != T_ERRO) {
        if (!tipo_compativel(esperado, e.tipo)) {
            erro_semantico(linha, "retorno do tipo %s em função que retorna %s",
                           tipo_nome(e.tipo), tipo_nome(esperado));
            return;
        }
        e = converte(e, esperado);
        emite_quad("return", e.place, NULL, NULL);
    } else {
        emite_quad("return", NULL, NULL, NULL);
    }
}

Args *args_novo(void)
{
    return calloc(1, sizeof(Args));
}

Args *args_add(Args *a, Expr e)
{
    if (a->n < MAX_PARAMS) {
        a->place[a->n] = e.place;
        a->tipo[a->n] = e.tipo;
    }
    a->n++;
    return a;
}

Expr chama(const char *nome, Args *a, int linha)
{
    Funcao *f = funcao_busca(nome);
    int ok = 1;

    if (!f) {
        erro_semantico(linha, "função '%s' chamada sem declaração", nome);
        return expr_erro();
    }
    if (a->n != f->nparams) {
        erro_semantico(linha, "função '%s' espera %d argumento(s), mas recebeu %d",
                       nome, f->nparams, a->n);
        return expr_erro();
    }
    for (int i = 0; i < a->n; i++) {
        if (a->tipo[i] == T_ERRO) {
            ok = 0;
        } else if (!tipo_compativel(f->params[i], a->tipo[i])) {
            erro_semantico(linha, "argumento %d de '%s': esperado %s, mas recebeu %s",
                           i + 1, nome, tipo_nome(f->params[i]), tipo_nome(a->tipo[i]));
            ok = 0;
        }
    }
    if (!ok)
        return expr_erro();

    /* converte todos antes, para que os 'param' fiquem juntos do 'call' */
    for (int i = 0; i < a->n; i++)
        a->place[i] = converte(expr_nova(a->place[i], a->tipo[i]), f->params[i]).place;
    for (int i = 0; i < a->n; i++)
        emite_quad("param", a->place[i], NULL, NULL);

    char *t = f->retorno == T_VOID ? NULL : novo_temp();
    emite_quad("call", nome, formata("%d", a->n), t);
    return expr_nova(t, f->retorno);
}

void adiciona_parametro(Tipo tipo, const char *nome, int linha)
{
    if (n_params == MAX_PARAMS) {
        erro_semantico(linha, "número máximo de parâmetros (%d) excedido", MAX_PARAMS);
        return;
    }
    params_tipo[n_params] = tipo;
    params_nome[n_params] = strdup(nome);
    n_params++;
}

void inicia_funcao(const char *nome, Tipo retorno, int linha)
{
    /* rótulos do simulador não diferenciam maiúsculas de minúsculas */
    for (int i = 0; i < n_funcoes; i++)
        if (!strcasecmp(funcoes[i].nome, nome)) {
            erro_semantico(linha, "função '%s' já declarada (como '%s')", nome, funcoes[i].nome);
            break;
        }
    verifica_limite(n_funcoes, MAX_FUNCOES, "funções");

    funcao_atual = n_funcoes++;
    Funcao *f = &funcoes[funcao_atual];
    f->nome    = strdup(nome);
    f->retorno = retorno;
    f->nparams = n_params;
    if (retorno == T_FLOAT)
        usa_float = 1;

    nivel_atual++;
    for (int i = 0; i < n_params; i++) {
        f->params[i] = params_tipo[i];
        Simbolo *s = declara_variavel(params_nome[i], params_tipo[i], linha);
        f->lugar_param[i] = s ? s->lugar : NULL;
    }
    n_params = 0;

    emite_quad("func", NULL, NULL, nome);
}

void finaliza_funcao(void)
{
    if (strcmp(codigo[n_quads - 1].op, "return"))
        emite_quad("return", NULL, NULL, NULL);
    escopo_sai();
}
