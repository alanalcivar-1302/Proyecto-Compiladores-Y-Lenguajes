/* minilang.y · Analizador sintáctico de MiniLang (Bison). Construye el árbol sintáctico (ast.h).
   AVANCE 1 (Semana 12): completen la gramática. Ya están hechas las declaraciones de tokens y de
   precedencia, el programa, la declaración de variables y la suma como modelo.
   SEMANA 15: agreguen la recuperación de errores con el token error.
   Use @1.first_line para la línea de una construcción (la línea de su primer símbolo). */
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
/* COMPLETAR: agreguen aquí los no terminales que creen (asignacion, si, mientras, imprimir, bloque, …) */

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
            | imprimir                          /* E1: mínimo para que 01_lexico.ml llegue hasta la línea 3 */
            /* COMPLETAR: asignación, si (con y sin sino), mientras, imprimir y la sentencia de su extensión.
               SEMANA 15: recuperación de errores, por ejemplo  | error ';' { $$ = NULL; yyerrok; } */
            ;
declaracion : TIPO ID ';'                       { $$ = nodo(N_DECL, @1.first_line); $$->texto = $1; $$->nombre = $2; }
            | TIPO ID '=' expr ';'              { $$ = nodo(N_DECL, @1.first_line); $$->texto = $1; $$->nombre = $2; $$->a = $4; }
            ;
imprimir    : IMPRIMIR '(' lista_expr ')' ';'   { $$ = nodo(N_IMPRIMIR, @1.first_line); $$->a = $3; }
            ;
lista_expr  : expr
            | lista_expr ',' expr               { $$ = agregar($1, $3); }
            ;
expr        : expr '+' expr                     { $$ = bin("+", $1, $3); }
            /* COMPLETAR: los demás operadores binarios, ! y el menos unario (%prec UMENOS), los paréntesis,
               los identificadores y los literales CAD y BOOL. */
            | ID                                { $$ = nodo(N_ID, @1.first_line); $$->nombre = $1; }
            | NUM                               { $$ = hoja(N_NUM, $1, @1.first_line); }
            ;
%%

void yyerror(const char *s) {
    reportar("sintáctico", yylloc.first_line, "%s", s);
}
