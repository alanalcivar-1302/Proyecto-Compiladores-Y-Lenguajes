/* main.c · Programa principal del compilador de MiniLang.

   Uso:  ./mlc programa.ml              genera programa.tac
         ./mlc programa.ml -o salida.tac
   Opciones:  -O  optimiza el código        -s  imprime la tabla de símbolos
              -a  imprime el árbol sintáctico   -p  solo análisis léxico y sintáctico
   Los errores salen por la salida de errores; si hay alguno no se genera el .tac y el código de salida es 1. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "comun.h"
#include "ast.h"
#include "tabla.h"
#include "tac.h"
#include "generador.h"
#include "optimizador.h"

extern FILE *yyin;
extern Nodo *raiz;
int yyparse(void);
int num_errores = 0;

void reportar(const char *clase, int linea, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "ERROR %s línea %d: ", clase, linea);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    num_errores++;
}

char *copiar(const char *s) { char *r = malloc(strlen(s) + 1); strcpy(r, s); return r; }

char *formato(const char *fmt, ...) {
    va_list ap; char buf[512];
    va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    return copiar(buf);
}

int main(int argc, char **argv) {
    const char *entrada = NULL, *salida = NULL;
    int optim = 0, tabla = 0, arbol = 0, solo_sintaxis = 0;
    for (int k = 1; k < argc; k++) {
        if (strcmp(argv[k], "-O") == 0) optim = 1;
        else if (strcmp(argv[k], "-s") == 0) tabla = 1;
        else if (strcmp(argv[k], "-a") == 0) arbol = 1;
        else if (strcmp(argv[k], "-p") == 0) solo_sintaxis = 1;
        else if (strcmp(argv[k], "-o") == 0 && k + 1 < argc) salida = argv[++k];
        else entrada = argv[k];
    }
    if (!entrada) { fprintf(stderr, "uso: %s programa.ml [-o salida.tac] [-O] [-s] [-a] [-p]\n", argv[0]); return 2; }
    yyin = fopen(entrada, "r");
    if (!yyin) { perror(entrada); return 2; }

    yyparse();
    if (arbol && raiz) imprimir_ast(raiz, 0);
    if (num_errores > 0) return 1;              /* con errores léxicos o sintácticos no se sigue */
    if (solo_sintaxis) { printf("Análisis sintáctico correcto.\n"); return 0; }

    generar_programa(raiz);
    if (tabla) ts_imprimir();
    if (num_errores > 0) return 1;
    if (optim) optimizar();

    char nombre[512];
    if (!salida) {
        snprintf(nombre, sizeof nombre, "%s", entrada);
        char *punto = strrchr(nombre, '.');
        if (punto) *punto = 0;
        strcat(nombre, ".tac");
        salida = nombre;
    }
    FILE *f = fopen(salida, "w");
    if (!f) { perror(salida); return 2; }
    escribir_codigo(f);
    fclose(f);
    return 0;
}
