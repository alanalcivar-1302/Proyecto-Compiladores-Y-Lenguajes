/* ast.h · Árbol sintáctico abstracto de MiniLang. */
#ifndef AST_H
#define AST_H

typedef enum {
    N_PROGRAMA,   /* a = lista de elementos (sentencias y procedimientos) */
    N_DECL,       /* texto = tipo, nombre = id, a = valor o NULL */
    N_ASIG,       /* nombre = id, a = valor */
    N_SI,         /* a = condición, b = bloque, c = bloque sino o NULL */
    N_MIENTRAS,   /* a = condición, b = bloque */
    N_IMPRIMIR,   /* a = lista de expresiones */
    N_BLOQUE,     /* a = lista de sentencias */
    N_BINARIO,    /* texto = operador, a = izquierda, b = derecha */
    N_UNARIO,     /* texto = "-" o "!", a = operando */
    N_ID,         /* nombre */
    N_NUM,        /* texto = lexema (con punto: real) */
    N_CAD,        /* texto = lexema con comillas */
    N_BOOL,       /* texto = "verdadero" o "falso" */
    /* extensión del Grupo 1 */
    N_PARA,       /* a = asignación inicial, b = condición, c = asignación de paso, d = bloque */
    N_HACER,      /* a = bloque, b = condición */
    /* extensión del Grupo 2 */
    N_DECL_ARR,   /* texto = tipo, nombre = id, valor = tamaño */
    N_ASIG_IDX,   /* nombre = arreglo, a = índice, b = valor */
    N_INDICE,     /* nombre = arreglo, a = índice (expresión) */
    /* extensión del Grupo 3 */
    N_SEGUN,      /* a = expresión, b = lista de N_CASO */
    N_CASO,       /* valor = constante (otro: es_otro = 1), a = bloque */
    /* extensión del Grupo 4 */
    N_PROC,       /* nombre, a = bloque */
    N_LLAMAR,     /* nombre */
    N_RETORNAR
} TipoNodo;

typedef struct Nodo {
    TipoNodo k;
    int linea;
    char *texto;          /* operador, tipo o lexema */
    char *nombre;         /* identificador */
    int valor;            /* tamaño de un arreglo o valor de un caso */
    int es_otro;          /* caso «otro» de segun */
    struct Nodo *a, *b, *c, *d;
    struct Nodo *sig;     /* siguiente elemento de una lista */
} Nodo;

Nodo *nodo(TipoNodo k, int linea);
Nodo *agregar(Nodo *lista, Nodo *n);      /* agrega n al final de la lista y devuelve la lista */
void imprimir_ast(Nodo *n, int nivel);    /* para depurar: mlc -a programa.ml */
#endif
