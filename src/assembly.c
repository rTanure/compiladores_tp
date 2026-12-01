/* Geração do código-alvo: traduz as quádruplas para o Assembly. */
#include <ctype.h>
#include <stdarg.h>
#include <string.h>
#include "assembly.h"

/* ==================== geração de código-alvo ====================
 *
 * R0      : valor de retorno das funções e registrador auxiliar das chamadas.
 * R1 a R7 : alocados por getReg, bloco básico a bloco básico.
 *
 * Cada nome presente no bloco tem um descritor que diz em qual registrador ele
 * está (descritor de registradores) e se a memória já tem o valor atual
 * (descritor de endereços). Um nome ocupa no máximo um registrador; um
 * registrador pode guardar vários nomes (depois de uma cópia x = y).
 */

static Descritor desc[MAX_DESC];
static int       n_desc;
static int       lider[MAX_QUADS];
static FILE     *alvo;
static int       funcao_gerada; /* função cujo código está sendo gerado */

static int eh_constante(const char *nome)
{
    return isdigit((unsigned char)nome[0]);
}

static void emite(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(alvo, "    ");
    vfprintf(alvo, fmt, ap);
    fprintf(alvo, "\n");
    va_end(ap);
}

/* Líderes: primeira instrução, destinos de desvio e instruções após desvios. */
static void marca_lideres(void)
{
    for (int i = 0; i < n_quads; i++) {
        const char *op = codigo[i].op;
        if (i == 0 || !strcmp(op, "func") || !strcmp(op, "label"))
            lider[i] = 1;
        if (i + 1 < n_quads &&
            (!strcmp(op, "goto") || !strcmp(op, "ifFalse") || !strcmp(op, "return")))
            lider[i + 1] = 1;
    }
}

/* Vivacidade: o valor de 'nome' é lido, a partir de 'ini', antes de ser
 * redefinido ou de acabar o bloco da instrução 'atual'? */
static int usado(const char *nome, int atual, int ini)
{
    for (int j = ini; j < n_quads && !(j > atual && lider[j]); j++) {
        const Quadrupla *q = &codigo[j];
        if (!strcmp(q->op, "func") || !strcmp(q->op, "label") || !strcmp(q->op, "goto"))
            continue;
        if (strcmp(q->op, "call") &&
            ((q->arg1 && !strcmp(q->arg1, nome)) || (q->arg2 && !strcmp(q->arg2, nome))))
            return 1;
        if (strcmp(q->op, "ifFalse") && q->result && !strcmp(q->result, nome))
            return 0;
    }
    return 0;
}

/* Variáveis alteradas sempre precisam ir para a memória; temporários, só se
 * ainda forem usados. */
static int precisa_salvar(const Descritor *d, int atual, int ini)
{
    return !d->na_memoria && (!eh_temporario(d->nome) || usado(d->nome, atual, ini));
}

static Descritor *descritor(const char *nome)
{
    for (int i = 0; i < n_desc; i++)
        if (!strcmp(desc[i].nome, nome))
            return &desc[i];
    verifica_limite(n_desc, MAX_DESC, "descritores");
    desc[n_desc] = (Descritor){ nome, -1, 1 };
    return &desc[n_desc++];
}

static void salva(Descritor *d)
{
    emite("ST   %s, R%d", d->nome, d->reg);
    d->na_memoria = 1;
}

/* Fim de bloco ou chamada: atualiza a memória (os registradores não mudam). */
static void salva_vivos(int i)
{
    for (int k = 0; k < n_desc; k++)
        if (desc[k].reg >= 0 && precisa_salvar(&desc[k], i, i + 1))
            salva(&desc[k]);
}

/* getReg: escolhe um registrador que não esteja em 'proibidos'. Prefere um
 * vazio, depois um só com valores descartáveis e, por último, o que exige menos
 * ST (spill). */
static int reg_livre(int i, int proibidos)
{
    int melhor = -1, melhor_custo = 0;

    for (int r = 1; r < NREG; r++) {
        if (proibidos & BIT(r))
            continue;
        int ocupado = 0, spills = 0;
        for (int k = 0; k < n_desc; k++)
            if (desc[k].reg == r) {
                ocupado = 1;
                spills += precisa_salvar(&desc[k], i, i);
            }
        int custo = ocupado + spills;
        if (melhor < 0 || custo < melhor_custo) {
            melhor = r;
            melhor_custo = custo;
        }
    }
    for (int k = 0; k < n_desc; k++)
        if (desc[k].reg == melhor) {
            if (precisa_salvar(&desc[k], i, i))
                salva(&desc[k]);
            desc[k].reg = -1;
        }
    return melhor;
}

/* Garante que 'nome' está em um registrador, emitindo LD só se preciso. */
static int carrega(int i, const char *nome, int proibidos)
{
    Descritor *d = descritor(nome);
    if (d->reg < 0) {
        int r = reg_livre(i, proibidos);
        emite("LD   R%d, %s%s", r, eh_constante(nome) ? "#" : "", nome);
        d->reg = r;
    }
    return d->reg;
}

/* LD em um registrador fixo (R0), sem alterar os descritores. */
static void carrega_fixo(int destino, const char *nome)
{
    const Descritor *d = descritor(nome);
    if (d->reg >= 0)
        emite("LD   R%d, R%d", destino, d->reg);
    else
        emite("LD   R%d, %s%s", destino, eh_constante(nome) ? "#" : "", nome);
}

/* Registrador do resultado x: reaproveita o de x, y ou z quando nada que está
 * nele ainda será necessário. */
static int reg_destino(int i, const char *x, int ry, int rz, int proibidos)
{
    int candidatos[] = { descritor(x)->reg, ry, rz };

    for (int c = 0; c < 3; c++) {
        int r = candidatos[c], serve = 1;
        if (r < 0 || (proibidos & BIT(r)))
            continue;
        for (int k = 0; k < n_desc; k++)
            if (desc[k].reg == r && strcmp(desc[k].nome, x) &&
                (usado(desc[k].nome, i, i + 1) || precisa_salvar(&desc[k], i, i + 1)))
                serve = 0;
        if (serve) {
            for (int k = 0; k < n_desc; k++)
                if (desc[k].reg == r)
                    desc[k].reg = -1;
            return r;
        }
    }
    if (ry >= 0) proibidos |= BIT(ry);
    if (rz >= 0) proibidos |= BIT(rz);
    return reg_livre(i, proibidos);
}

static void define_valor(const char *nome, int r)
{
    Descritor *d = descritor(nome);
    d->reg = r;
    d->na_memoria = 0;
}

/* Operações binárias: 'inverte' troca os operandos e 'nega' inverte o resultado.
 * Assim, a > b é b < a, e a <= b é !(b < a). */
static const struct {
    const char *op, *instrucao;
    int inverte, nega;
} OPERACOES[] = {
    { "+",  "ADD", 0, 0 }, { "-",  "SUB", 0, 0 }, { "*",  "MUL", 0, 0 },
    { "/",  "DIV", 0, 0 }, { "%",  "MOD", 0, 0 }, { "==", "SEQ", 0, 0 },
    { "!=", "SEQ", 0, 1 }, { "<",  "SLT", 0, 0 }, { ">",  "SLT", 1, 0 },
    { "<=", "SLT", 1, 1 }, { ">=", "SLT", 0, 1 },
};

static void gera_operacao(int i)
{
    const Quadrupla *q = &codigo[i];
    const char *op = q->op;
    int logica = !strcmp(op, "&&") || !strcmp(op, "||");
    int k = 0;
    if (!logica && q->arg2)
        while (strcmp(OPERACOES[k].op, op))
            k++;

    int a = carrega(i, q->arg1, 0);
    int b = q->arg2 ? carrega(i, q->arg2, BIT(a)) : -1;
    int usados = BIT(a) | (b >= 0 ? BIT(b) : 0);

    /* algumas operações precisam de um registrador com zero */
    int z = -1;
    if (logica || !q->arg2 || OPERACOES[k].nega)
        z = carrega(i, "0", usados);

    int proibidos = z >= 0 ? BIT(z) : 0;
    if (logica)                 /* && e || ainda leem 'b' depois de escrever em 'd' */
        proibidos |= usados;
    int d = reg_destino(i, q->result, a, b, proibidos);

    if (logica) {
        int s = reg_livre(i, usados | BIT(z) | BIT(d));
        emite("SEQ  R%d, R%d, R%d", d, a, z);       /* d = (a == 0)  */
        emite("SEQ  R%d, R%d, R%d", s, b, z);       /* s = (b == 0)  */
        emite("%-4s R%d, R%d, R%d", op[0] == '&' ? "OR" : "AND", d, d, s);
        emite("SEQ  R%d, R%d, R%d", d, d, z);       /* nega (De Morgan) */
    } else if (!q->arg2) {
        if (op[0] == '!')
            emite("SEQ  R%d, R%d, R%d", d, a, z);
        else
            emite("SUB  R%d, R%d, R%d", d, z, a);
    } else {
        int inverte = OPERACOES[k].inverte;
        emite("%s  R%d, R%d, R%d", OPERACOES[k].instrucao, d, inverte ? b : a, inverte ? a : b);
        if (OPERACOES[k].nega)
            emite("SEQ  R%d, R%d, R%d", d, d, z);
    }
    define_valor(q->result, d);
}

/*
 * Convenção de chamada. A máquina não tem acesso indireto à memória, então cada
 * variável tem um endereço fixo e a pilha guarda o que a recursão sobrescreve:
 *   1. a memória é atualizada;
 *   2. em chamada recursiva, empilha parâmetros, locais e temporários vivos;
 *   3. empilha os argumentos e os desempilha nos parâmetros da função chamada;
 *   4. CALL; o resultado volta em R0;
 *   5. restaura o que foi empilhado no passo 2.
 */
static void gera_chamada(int i)
{
    static const char *salvos[MAX_SIMBOLOS + MAX_DESC];
    const Quadrupla *q = &codigo[i];
    const Funcao *f = funcao_busca(q->arg1);
    int n_salvos = 0;

    salva_vivos(i);

    if (f == &funcoes[funcao_gerada]) {
        for (int k = 0; k < n_simbolos; k++)
            if (simbolos[k].funcao == funcao_gerada)
                salvos[n_salvos++] = simbolos[k].lugar;
        for (int k = 0; k < n_desc; k++)
            if (eh_temporario(desc[k].nome) && usado(desc[k].nome, i, i + 1))
                salvos[n_salvos++] = desc[k].nome;
    }
    for (int k = 0; k < n_salvos; k++) {
        emite("LD   R0, %s", salvos[k]);
        emite("PUSH R0");
    }

    for (int k = i - f->nparams; k < i; k++) {
        const Descritor *d = descritor(codigo[k].arg1);
        if (d->reg >= 0) {
            emite("PUSH R%d", d->reg);
        } else {
            carrega_fixo(0, codigo[k].arg1);
            emite("PUSH R0");
        }
    }
    for (int k = f->nparams - 1; k >= 0; k--) {
        emite("POP  R0");
        emite("ST   %s, R0", f->lugar_param[k]);
    }

    emite("CALL %s", f->nome);
    n_desc = 0;                 /* a função chamada usa os mesmos registradores */

    for (int k = n_salvos - 1; k >= 0; k--) {
        emite("POP  R1");
        emite("ST   %s, R1", salvos[k]);
    }
    if (q->result) {
        emite("MOV  R1, R0");
        define_valor(q->result, 1);
    }
}

void gera_codigo_alvo(FILE *saida)
{
    alvo = saida;
    marca_lideres();

    /* toda variável começa em zero (a recursão empilha inclusive as não usadas) */
    if (n_simbolos > 0)
        emite("LD   R1, #0");
    for (int k = 0; k < n_simbolos; k++)
        emite("ST   %s, R1", simbolos[k].lugar);

    /* a execução começa na primeira linha */
    if (strcmp(codigo[0].result, "principal"))
        emite("BR   principal");

    for (int i = 0; i < n_quads; i++) {
        const Quadrupla *q = &codigo[i];

        if (lider[i]) {
            /* se o bloco anterior "cai" neste, grava o que ele alterou */
            if (i > 0 && strcmp(codigo[i - 1].op, "goto") &&
                strcmp(codigo[i - 1].op, "ifFalse") && strcmp(codigo[i - 1].op, "return"))
                salva_vivos(i - 1);
            n_desc = 0;
        }
        fprintf(alvo, "; ");
        imprime_quad(alvo, q);

        if (!strcmp(q->op, "func")) {
            funcao_gerada = (int)(funcao_busca(q->result) - funcoes);
            fprintf(alvo, "%s:\n", q->result);
        } else if (!strcmp(q->op, "label")) {
            fprintf(alvo, "%s:\n", q->result);
        } else if (!strcmp(q->op, "goto")) {
            salva_vivos(i);
            emite("BR   %s", q->result);
        } else if (!strcmp(q->op, "ifFalse")) {
            int r = carrega(i, q->arg1, 0);
            salva_vivos(i);
            emite("BEQZ R%d, %s", r, q->result);
        } else if (!strcmp(q->op, "=")) {
            int r = carrega(i, q->arg1, 0);
            define_valor(q->result, r);
        } else if (!strcmp(q->op, "param")) {
            continue;                   /* tratado junto com o 'call' */
        } else if (!strcmp(q->op, "call")) {
            gera_chamada(i);
        } else if (!strcmp(q->op, "return")) {
            salva_vivos(i);
            if (q->arg1)
                carrega_fixo(0, q->arg1);
            emite(strcmp(funcoes[funcao_gerada].nome, "principal") ? "RET" : "HALT");
        } else {
            gera_operacao(i);
        }
    }
}
