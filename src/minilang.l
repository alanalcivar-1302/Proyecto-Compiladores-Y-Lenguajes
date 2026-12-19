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
static int linea_comentario = 0;   /* línea donde empezó un comentario de bloque */
%}
%option noyywrap nounput noinput yylineno

%x COMENTARIO

DIGITO   [0-9]
LETRA    [A-Za-z]

%%
[ \t\r\n]+                  ;                       /* espacios y saltos de línea */
"//".*                      ;                       /* comentario hasta el fin de la línea */

"/*"                        { linea_comentario = yylineno; BEGIN(COMENTARIO); }   /* comentario de bloque */
<COMENTARIO>"*/"            { BEGIN(INITIAL); }
<COMENTARIO>[^*\n]+         ;                       /* contenido del comentario (los \n los cuenta yylineno) */
<COMENTARIO>"*"              ;
<COMENTARIO>\n              ;
<COMENTARIO><<EOF>>         { reportar("léxico", linea_comentario, "comentario sin cerrar"); BEGIN(INITIAL); yyterminate(); }

"entero"                    { yylval.texto = copiar(yytext); return TIPO; }
"real"                      { yylval.texto = copiar(yytext); return TIPO; }
"si"                        { return SI; }
"sino"                      { return SINO; }
"cadena"                    { yylval.texto = copiar(yytext); return TIPO; }
"logico"                    { yylval.texto = copiar(yytext); return TIPO; }
"mientras"                  { return MIENTRAS; }
"imprimir"                  { return IMPRIMIR; }
"verdadero"                 { yylval.texto = copiar(yytext); return BOOL; }
"falso"                     { yylval.texto = copiar(yytext); return BOOL; }
"para"                      { return PARA; }
"hacer"                     { return HACER; }
"segun"                     { return SEGUN; }
"caso"                      { return CASO; }
"otro"                      { return OTRO; }
"procedimiento"             { return PROCEDIMIENTO; }
"retornar"                  { return RETORNAR; }

{LETRA}({LETRA}|{DIGITO}|_)*  { yylval.texto = copiar(yytext); return ID; }
{DIGITO}+("."{DIGITO}+)?    { yylval.texto = copiar(yytext); return NUM; }
\"[^\"\n]*\"                { yylval.texto = copiar(yytext); return CAD; }     /* cadena en una sola línea (con comillas) */
\"[^\"\n]*                   { reportar("léxico", yylineno, "cadena sin cerrar"); }

"||"                        { return OR; }
"&&"                        { return AND; }
"=="                        { return EQ; }
"!="                        { return NE; }
"<="                        { return LE; }
">="                        { return GE; }
[-+*/%<>=!(){};,\[\]:]      { return yytext[0]; }

.                           { reportar("léxico", yylineno, "carácter no válido '%s'", yytext); }
%%
