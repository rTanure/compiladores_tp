%option yylineno noyywrap nounput noinput

%{
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "parser.tab.h"

#define YY_USER_ACTION yylloc.first_line = yylineno;

int erros_lexicos = 0;

static void erro_lexico(const char *descricao)
{
    fprintf(stderr, "Erro léxico na linha %d: %s '%s'\n", yylineno, descricao, yytext);
    erros_lexicos++;
}

static int token_id_invalido(void)
{
    if (isupper((unsigned char)yytext[0]))
        return TK_ID_GLOBAL;
    for (const char *p = yytext; *p; p++)
        if (isupper((unsigned char)*p))
            return TK_ID_FUNC;
    return TK_ID_LOCAL;
}

static int token_texto(int token)
{
    yylval.sval = strdup(yytext);
    return token;
}
%}

ID_GERAL        [A-Za-z_][A-Za-z0-9_]*
GLOBAL          [A-Z][A-Z0-9_]*
LOCAL           [a-z][a-z0-9_]*
FUNCAO          [a-z]+[A-Z][a-zA-Z0-9]*

INT             [0-9]+
FLOAT           [0-9]+\.[0-9]+

%%

"int"           { return TK_TYPE_INT; }
"float"         { return TK_TYPE_FLOAT; }
"void"          { return TK_TYPE_VOID; }
"if"            { return TK_IF; }
"else"          { return TK_ELSE; }
"while"         { return TK_WHILE; }
"return"        { return TK_RETURN; }
"principal"     { return TK_PRINCIPAL; }

{INT}           { return token_texto(TK_INT); }
{FLOAT}         { return token_texto(TK_FLOAT); }

{INT}{ID_GERAL}         { erro_lexico("inteiro malformado"); return token_texto(TK_INT); }
{FLOAT}{ID_GERAL}       { erro_lexico("float malformado"); return token_texto(TK_FLOAT); }
{INT}(\.{INT}){2,}      { erro_lexico("float malformado"); return token_texto(TK_FLOAT); }
{INT}\.                 { erro_lexico("float malformado"); return token_texto(TK_FLOAT); }
\.{INT}                 { erro_lexico("float malformado"); return token_texto(TK_FLOAT); }

{GLOBAL}        { return token_texto(TK_ID_GLOBAL); }
{LOCAL}         { return token_texto(TK_ID_LOCAL); }
{FUNCAO}        { return token_texto(TK_ID_FUNC); }
{ID_GERAL}      { erro_lexico("identificador inválido"); return token_texto(token_id_invalido()); }

">="            { return TK_OP_GEQ; }
"<="            { return TK_OP_LEQ; }
"=="            { return TK_OP_EQ; }
"!="            { return TK_OP_NEQ; }
"&&"            { return TK_OP_AND; }
"||"            { return TK_OP_OR; }
"<"             { return TK_OP_LT; }
">"             { return TK_OP_GT; }
"!"             { return TK_OP_NOT; }
"+"             { return TK_OP_ADD; }
"-"             { return TK_OP_SUB; }
"*"             { return TK_OP_MUL; }
"/"             { return TK_OP_DIV; }
"%"             { return TK_OP_MOD; }
"="             { return TK_ASSIGN; }

"("             { return TK_LPAREN; }
")"             { return TK_RPAREN; }
"{"             { return TK_LBRACE; }
"}"             { return TK_RBRACE; }
","             { return TK_COMMA; }
";"             { return TK_SEMICOLON; }

[ \t\r\n]+      { }

.               { erro_lexico("caractere inválido"); }
