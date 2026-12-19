/* comun.h · Declaraciones compartidas por todos los módulos del compilador de MiniLang. */
#ifndef COMUN_H
#define COMUN_H
#include <stdio.h>

/* Cuenta los errores e informa cada uno en la salida de errores con el formato que esperan las pruebas:
       ERROR <clase> línea <n>: <mensaje>
   clase es "léxico", "sintáctico" o "semántico". */
void reportar(const char *clase, int linea, const char *formato, ...);
extern int num_errores;
extern int yylineno;

char *copiar(const char *s);              /* strdup portátil */
char *formato(const char *fmt, ...);      /* sprintf en memoria nueva */
#endif
