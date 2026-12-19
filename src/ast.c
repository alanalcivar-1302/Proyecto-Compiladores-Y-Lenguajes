/* ast.c · Construcción e impresión del árbol sintáctico. */
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

Nodo *nodo(TipoNodo k, int linea) {
    Nodo *n = calloc(1, sizeof(Nodo));
    n->k = k; n->linea = linea;
    return n;
}

Nodo *agregar(Nodo *lista, Nodo *n) {
    if (!lista) return n;
    if (!n) return lista;
    Nodo *p = lista;
    while (p->sig) p = p->sig;
    p->sig = n;
    return lista;
}

static const char *NOMBRES[] = {"programa", "decl", "asig", "si", "mientras", "imprimir", "bloque", "binario",
    "unario", "id", "num", "cad", "bool", "para", "hacer", "decl_arreglo", "asig_indice", "indice", "segun",
    "caso", "proc", "llamar", "retornar"};

void imprimir_ast(Nodo *n, int nivel) {
    for (; n; n = n->sig) {
        printf("%*s%s", nivel * 2, "", NOMBRES[n->k]);
        if (n->texto) printf(" %s", n->texto);
        if (n->nombre) printf(" %s", n->nombre);
        if (n->k == N_DECL_ARR) printf(" [%d]", n->valor);
        if (n->k == N_CASO) { if (n->es_otro) printf(" otro"); else printf(" %d", n->valor); }
        printf("   (línea %d)\n", n->linea);
        imprimir_ast(n->a, nivel + 1); imprimir_ast(n->b, nivel + 1);
        imprimir_ast(n->c, nivel + 1); imprimir_ast(n->d, nivel + 1);
    }
}
