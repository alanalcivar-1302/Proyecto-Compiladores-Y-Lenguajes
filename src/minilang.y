/* minilang.y · Analizador sintáctico de MiniLang (Bison). Construye el árbol sintáctico (ast.h).
   E2 (Semana 12): gramática común completa (declaraciones, asignación, si / sino / sino si, mientras,
   imprimir, bloques y expresiones) más la sintaxis de la extensión del Grupo 3 (segun / caso / otro).
   SEMANA 15: agregar la recuperación de errores con el token error.
   Se usa @1.first_line para la línea de una construcción (la línea de su primer símbolo). */
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "comun.h"
#include "ast.h"

int yylex(void);
void yyerror(const char *s);
Nodo *raiz = NULL;

static Nodo *hoja(TipoNodo k, char *texto, int linea) { Nodo *n = nodo(k, linea); n->texto = texto; return n; }
static Nodo *bin(char *op, Nodo *a, Nodo *b) { Nodo *n = nodo(N_BINARIO, a->linea); n->texto = op; n->a = a; n->b = b; return n; }
%}

%define parse.error verbose
%locations

%union {
    char *texto;
    struct Nodo *nodo;
}

%token <texto> TIPO ID NUM CAD BOOL
%token SI SINO MIENTRAS IMPRIMIR PARA HACER SEGUN CASO OTRO PROCEDIMIENTO RETORNAR
%token OR AND EQ NE LE GE

%type <nodo> programa elementos elemento sentencias sentencia declaracion expr imprimir lista_expr
%type <nodo> asignacion si mientras bloque segun casos caso caso_otro

/* precedencia de menor a mayor (como en C) */
%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/' '%'
%precedence '!' UMENOS

%%
programa    : elementos                         { raiz = nodo(N_PROGRAMA, 1); raiz->a = $1; $$ = raiz; }
            ;
elementos   : %empty                            { $$ = NULL; }
            | elementos elemento                { $$ = agregar($1, $2); }
            ;
elemento    : sentencia
            /* COMPLETAR (solo el Grupo 4): | procedimiento */
            ;
sentencias  : %empty                            { $$ = NULL; }
            | sentencias sentencia              { $$ = agregar($1, $2); }
            ;
sentencia   : declaracion
            | asignacion
            | si
            | mientras
            | imprimir
            | segun                             /* extensión del Grupo 3 */
            | error ';'                         { $$ = NULL; yyerrok; }   /* recuperación: sigue después del ';' */
            ;
declaracion : TIPO ID ';'                       { $$ = nodo(N_DECL, @1.first_line); $$->texto = $1; $$->nombre = $2; }
            | TIPO ID '=' expr ';'              { $$ = nodo(N_DECL, @1.first_line); $$->texto = $1; $$->nombre = $2; $$->a = $4; }
            ;
asignacion  : ID '=' expr ';'                   { $$ = nodo(N_ASIG, @1.first_line); $$->nombre = $1; $$->a = $3; }
            ;
bloque      : '{' sentencias '}'                { $$ = nodo(N_BLOQUE, @1.first_line); $$->a = $2; }
            ;
si          : SI '(' expr ')' bloque            { $$ = nodo(N_SI, @1.first_line); $$->a = $3; $$->b = $5; }
            | SI '(' expr ')' bloque SINO bloque
                                                { $$ = nodo(N_SI, @1.first_line); $$->a = $3; $$->b = $5; $$->c = $7; }
            | SI '(' expr ')' bloque SINO si    /* sino si: el si anidado queda dentro de un bloque */
                                                { $$ = nodo(N_SI, @1.first_line); $$->a = $3; $$->b = $5;
                                                  $$->c = nodo(N_BLOQUE, @7.first_line); $$->c->a = $7; }
            ;
mientras    : MIENTRAS '(' expr ')' bloque      { $$ = nodo(N_MIENTRAS, @1.first_line); $$->a = $3; $$->b = $5; }
            ;
/* Extensión del Grupo 3:  segun (e) { caso 1: ... caso 2: ... otro: ... }
   Cada caso es un bloque (ámbito propio); «otro» es opcional y va al final. */
segun       : SEGUN '(' expr ')' '{' casos '}'
                                                { $$ = nodo(N_SEGUN, @1.first_line); $$->a = $3; $$->b = $6; }
            | SEGUN '(' expr ')' '{' casos caso_otro '}'
                                                { $$ = nodo(N_SEGUN, @1.first_line); $$->a = $3; $$->b = agregar($6, $7); }
            ;
casos       : %empty                            { $$ = NULL; }
            | casos caso                        { $$ = agregar($1, $2); }
            ;
caso        : CASO NUM ':' sentencias           { $$ = nodo(N_CASO, @1.first_line); $$->valor = atoi($2);
                                                  $$->a = nodo(N_BLOQUE, @1.first_line); $$->a->a = $4; }
            | CASO '-' NUM ':' sentencias       { $$ = nodo(N_CASO, @1.first_line); $$->valor = -atoi($3);
                                                  $$->a = nodo(N_BLOQUE, @1.first_line); $$->a->a = $5; }
            ;
caso_otro   : OTRO ':' sentencias               { $$ = nodo(N_CASO, @1.first_line); $$->es_otro = 1;
                                                  $$->a = nodo(N_BLOQUE, @1.first_line); $$->a->a = $3; }
            ;
imprimir    : IMPRIMIR '(' lista_expr ')' ';'   { $$ = nodo(N_IMPRIMIR, @1.first_line); $$->a = $3; }
            ;
lista_expr  : expr
            | lista_expr ',' expr               { $$ = agregar($1, $3); }
            ;
expr        : expr '+' expr                     { $$ = bin("+", $1, $3); }
            | expr '-' expr                     { $$ = bin("-", $1, $3); }
            | expr '*' expr                     { $$ = bin("*", $1, $3); }
            | expr '/' expr                     { $$ = bin("/", $1, $3); }
            | expr '%' expr                     { $$ = bin("%", $1, $3); }
            | expr '<' expr                     { $$ = bin("<", $1, $3); }
            | expr '>' expr                     { $$ = bin(">", $1, $3); }
            | expr LE expr                      { $$ = bin("<=", $1, $3); }
            | expr GE expr                      { $$ = bin(">=", $1, $3); }
            | expr EQ expr                      { $$ = bin("==", $1, $3); }
            | expr NE expr                      { $$ = bin("!=", $1, $3); }
            | expr AND expr                     { $$ = bin("&&", $1, $3); }
            | expr OR expr                      { $$ = bin("||", $1, $3); }
            | '-' expr %prec UMENOS             { $$ = nodo(N_UNARIO, @1.first_line); $$->texto = "-"; $$->a = $2; }
            | '!' expr                          { $$ = nodo(N_UNARIO, @1.first_line); $$->texto = "!"; $$->a = $2; }
            | '(' expr ')'                      { $$ = $2; }
            | ID                                { $$ = nodo(N_ID, @1.first_line); $$->nombre = $1; }
            | NUM                               { $$ = hoja(N_NUM, $1, @1.first_line); }
            | CAD                               { $$ = hoja(N_CAD, $1, @1.first_line); }
            | BOOL                              { $$ = hoja(N_BOOL, $1, @1.first_line); }
            ;
%%

void yyerror(const char *s) {
    reportar("sintáctico", yylloc.first_line, "%s", s);
}
