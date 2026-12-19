/* minilang.l · Analizador léxico de MiniLang (Flex).
   AVANCE 1 (Semanas 11 y 12). Ya están hechos los espacios, los comentarios, algunas palabras
   reservadas, los identificadores y los números. Completen lo marcado con COMPLETAR.
   Cada token lleva su línea en yylloc (lo hace YY_USER_ACTION): no lo cambien. */
%{
#include <string.h>
#include "comun.h"
#include "ast.h"
#include "minilang.tab.h"
#define YY_USER_ACTION yylloc.first_line = yylloc.last_line = yylineno;
%}
%option noyywrap nounput noinput yylineno

DIGITO   [0-9]
LETRA    [A-Za-z]

%%
[ \t\r\n]+                  ;                       /* espacios y saltos de línea */
"//".*                      ;                       /* comentario hasta el fin de la línea */

"entero"                    { yylval.texto = copiar(yytext); return TIPO; }
"real"                      { yylval.texto = copiar(yytext); return TIPO; }
"si"                        { return SI; }
"sino"                      { return SINO; }
    /* COMPLETAR: los tipos cadena y logico (token TIPO); mientras, imprimir;
       verdadero y falso (token BOOL, con su texto en yylval.texto);
       y las palabras reservadas de las extensiones: para, hacer, segun, caso, otro, procedimiento, retornar.
       Todas las palabras reservadas deben ir ANTES de la regla de los identificadores. */

{LETRA}({LETRA}|{DIGITO}|_)*  { yylval.texto = copiar(yytext); return ID; }
{DIGITO}+("."{DIGITO}+)?    { yylval.texto = copiar(yytext); return NUM; }
    /* COMPLETAR: cadenas entre comillas dobles en una sola línea (token CAD, con las comillas en el texto)
       y una cadena sin cerrar:  reportar("léxico", yylineno, "cadena sin cerrar"); */

    /* COMPLETAR: los operadores de dos caracteres || && == != <= >= (tokens OR AND EQ NE LE GE)
       y los de un carácter  - + * / % < > = ! ( ) { } ; , [ ] :   (devuelvan yytext[0]) */

.                           { reportar("léxico", yylineno, "carácter no válido '%s'", yytext); }
%%
