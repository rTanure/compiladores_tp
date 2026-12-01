%code requires {
#include "semantico.h"
}

%code {
#include <stdio.h>
#include "saida.h"

int yylex(void);
void yyerror(const char *s);
}

%locations
%define parse.error custom
%define parse.lac full

%union {
    char *sval;
    Tipo  tipo;
    Expr  expr;
    Args *args;
}

%token <sval> TK_ID_GLOBAL "identificador global"
%token <sval> TK_ID_LOCAL  "identificador local"
%token <sval> TK_ID_FUNC   "nome de função"
%token <sval> TK_INT       "número inteiro"
%token <sval> TK_FLOAT     "número float"

%token TK_TYPE_INT   "int"
%token TK_TYPE_FLOAT "float"
%token TK_TYPE_VOID  "void"
%token TK_IF         "if"
%token TK_ELSE       "else"
%token TK_WHILE      "while"
%token TK_RETURN     "return"
%token TK_PRINCIPAL  "principal"

%token TK_OP_EQ  "=="
%token TK_OP_NEQ "!="
%token TK_OP_LT  "<"
%token TK_OP_GT  ">"
%token TK_OP_GEQ ">="
%token TK_OP_LEQ "<="
%token TK_OP_AND "&&"
%token TK_OP_OR  "||"
%token TK_OP_NOT "!"
%token TK_OP_ADD "+"
%token TK_OP_SUB "-"
%token TK_OP_MUL "*"
%token TK_OP_DIV "/"
%token TK_OP_MOD "%"
%token TK_ASSIGN "="

%token TK_LPAREN    "("
%token TK_RPAREN    ")"
%token TK_LBRACE    "{"
%token TK_RBRACE    "}"
%token TK_COMMA     ","
%token TK_SEMICOLON ";"

%precedence IF_SEM_ELSE
%precedence TK_ELSE

%left TK_OP_OR
%left TK_OP_AND
%left TK_OP_EQ TK_OP_NEQ
%left TK_OP_LT TK_OP_GT TK_OP_LEQ TK_OP_GEQ
%left TK_OP_ADD TK_OP_SUB
%left TK_OP_MUL TK_OP_DIV TK_OP_MOD
%precedence TK_OP_NOT UMINUS

%type <tipo> tipo tipo_retorno
%type <sval> variavel if_cabeca while_inicio
%type <expr> expressao chamada_funcao
%type <args> argumentos_opt lista_argumentos

%%

programa:
      %empty
    | programa elemento
    ;

elemento:
      declaracao_global
    | declaracao_funcao
    | funcao_principal
    | error
    ;

/* ---------- declarações ---------- */

tipo:
      TK_TYPE_INT   { $$ = T_INT; }
    | TK_TYPE_FLOAT { $$ = T_FLOAT; }
    ;

tipo_retorno:
      tipo          { $$ = $1; }
    | TK_TYPE_VOID  { $$ = T_VOID; }
    ;

variavel:
      TK_ID_GLOBAL
    | TK_ID_LOCAL
    ;

declaracao_global:
    tipo TK_ID_GLOBAL TK_SEMICOLON { declara_variavel($2, $1, @2.first_line); }
    ;

declaracao_local:
    tipo TK_ID_LOCAL TK_SEMICOLON { declara_variavel($2, $1, @2.first_line); }
    ;

/* ---------- funções ---------- */

declaracao_funcao:
    cabecalho_funcao corpo_funcao
    ;

cabecalho_funcao:
    tipo_retorno TK_ID_FUNC TK_LPAREN parametros_opt TK_RPAREN
        { inicia_funcao($2, $1, @2.first_line); }
    ;

funcao_principal:
    cabecalho_principal corpo_funcao
    ;

cabecalho_principal:
    tipo_retorno TK_PRINCIPAL TK_LPAREN TK_RPAREN
        { inicia_funcao("principal", $1, @2.first_line); }
    ;

parametros_opt:
      %empty
    | lista_parametros
    ;

lista_parametros:
      parametro
    | lista_parametros TK_COMMA parametro
    ;

parametro:
    tipo TK_ID_LOCAL { adiciona_parametro($1, $2, @2.first_line); }
    ;

corpo_funcao:
    TK_LBRACE comandos TK_RBRACE { finaliza_funcao(); }
    ;

/* ---------- comandos ---------- */

bloco:
    TK_LBRACE { nivel_atual++; } comandos TK_RBRACE { escopo_sai(); }
    ;

comandos:
      %empty
    | comandos comando
    ;

comando:
      declaracao_local
    | variavel TK_ASSIGN expressao TK_SEMICOLON { atribui($1, $3, @1.first_line); }
    | chamada_funcao TK_SEMICOLON
    | comando_if
    | comando_while
    | comando_return
    | bloco
    | error TK_SEMICOLON { yyerrok; }
    | error
    ;

if_cabeca:
    TK_IF TK_LPAREN expressao TK_RPAREN
        { $$ = novo_rotulo(); emite_quad("ifFalse", $3.place, NULL, $$); }
    ;

comando_if:
      if_cabeca comando %prec IF_SEM_ELSE
        { emite_quad("label", NULL, NULL, $1); }
    | if_cabeca comando TK_ELSE
        {
            $<sval>$ = novo_rotulo();
            emite_quad("goto", NULL, NULL, $<sval>$);
            emite_quad("label", NULL, NULL, $1);
        }
      comando
        { emite_quad("label", NULL, NULL, $<sval>4); }
    ;

while_inicio:
    TK_WHILE { $$ = novo_rotulo(); emite_quad("label", NULL, NULL, $$); }
    ;

comando_while:
    while_inicio TK_LPAREN expressao TK_RPAREN
        { $<sval>$ = novo_rotulo(); emite_quad("ifFalse", $3.place, NULL, $<sval>$); }
      comando
        {
            emite_quad("goto", NULL, NULL, $1);
            emite_quad("label", NULL, NULL, $<sval>5);
        }
    ;

comando_return:
      TK_RETURN TK_SEMICOLON           { retorna(0, expr_erro(), @1.first_line); }
    | TK_RETURN expressao TK_SEMICOLON { retorna(1, $2, @1.first_line); }
    ;

/* ---------- chamadas ---------- */

chamada_funcao:
    TK_ID_FUNC TK_LPAREN argumentos_opt TK_RPAREN { $$ = chama($1, $3, @1.first_line); }
    ;

argumentos_opt:
      %empty           { $$ = args_novo(); }
    | lista_argumentos
    ;

lista_argumentos:
      expressao                              { $$ = args_add(args_novo(), $1); }
    | lista_argumentos TK_COMMA expressao    { $$ = args_add($1, $3); }
    ;

/* ---------- expressões ---------- */

expressao:
      TK_INT   { $$ = literal_int($1, @1.first_line); }
    | TK_FLOAT { $$ = expr_nova($1, T_FLOAT); usa_float = 1; }
    | variavel { $$ = usa_variavel($1, @1.first_line); }
    | chamada_funcao
        {
            if ($1.tipo == T_VOID) {
                erro_semantico(@1.first_line, "função void não produz valor para uso em expressão");
                $$ = expr_erro();
            } else {
                $$ = $1;
            }
        }
    | TK_LPAREN expressao TK_RPAREN { $$ = $2; }

    | expressao TK_OP_ADD expressao { $$ = binaria("+",  ARITMETICA, $1, $3, @2.first_line); }
    | expressao TK_OP_SUB expressao { $$ = binaria("-",  ARITMETICA, $1, $3, @2.first_line); }
    | expressao TK_OP_MUL expressao { $$ = binaria("*",  ARITMETICA, $1, $3, @2.first_line); }
    | expressao TK_OP_DIV expressao { $$ = binaria("/",  ARITMETICA, $1, $3, @2.first_line); }
    | expressao TK_OP_MOD expressao { $$ = binaria("%",  RESTO,      $1, $3, @2.first_line); }

    | expressao TK_OP_EQ  expressao { $$ = binaria("==", RELACIONAL, $1, $3, @2.first_line); }
    | expressao TK_OP_NEQ expressao { $$ = binaria("!=", RELACIONAL, $1, $3, @2.first_line); }
    | expressao TK_OP_LT  expressao { $$ = binaria("<",  RELACIONAL, $1, $3, @2.first_line); }
    | expressao TK_OP_GT  expressao { $$ = binaria(">",  RELACIONAL, $1, $3, @2.first_line); }
    | expressao TK_OP_LEQ expressao { $$ = binaria("<=", RELACIONAL, $1, $3, @2.first_line); }
    | expressao TK_OP_GEQ expressao { $$ = binaria(">=", RELACIONAL, $1, $3, @2.first_line); }

    | expressao TK_OP_AND expressao { $$ = binaria("&&", LOGICA, $1, $3, @2.first_line); }
    | expressao TK_OP_OR  expressao { $$ = binaria("||", LOGICA, $1, $3, @2.first_line); }

    | TK_OP_NOT expressao                { $$ = unaria("!", $2, @1.first_line); }
    | TK_OP_SUB expressao %prec UMINUS   { $$ = unaria("-", $2, @1.first_line); }
    ;

%%

static const char *nome_simbolo(yysymbol_kind_t s)
{
    return s == YYSYMBOL_YYEOF ? "fim do arquivo" : yysymbol_name(s);
}

int yyreport_syntax_error(const yypcontext_t *ctx)
{
    enum { MAX_ESPERADOS = 5 };
    yysymbol_kind_t esperados[MAX_ESPERADOS];
    yysymbol_kind_t encontrado = yypcontext_token(ctx);
    int n = yypcontext_expected_tokens(ctx, esperados, MAX_ESPERADOS);

    fprintf(stderr, "Erro sintático na linha %d: encontrado %s",
            yypcontext_location(ctx)->first_line,
            nome_simbolo(encontrado));
    if (n > 0 && n < MAX_ESPERADOS) {
        fprintf(stderr, ", esperado ");
        for (int i = 0; i < n; i++)
            fprintf(stderr, "%s%s", i ? (i == n - 1 ? " ou " : ", ") : "", nome_simbolo(esperados[i]));
    }
    fprintf(stderr, "\n");
    erros_sintaticos++;
    return 0;
}

void yyerror(const char *s)
{
    fprintf(stderr, "%s\n", s);
    erros_sintaticos++;
}
