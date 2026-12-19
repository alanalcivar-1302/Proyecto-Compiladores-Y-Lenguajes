/* tabla.h · Tabla de símbolos con ámbitos anidados. */
#ifndef TABLA_H
#define TABLA_H

typedef struct Simbolo {
    char *nombre;         /* nombre en MiniLang */
    char *tipo;           /* entero, real, cadena, logico */
    char *nombre_tac;     /* nombre único en el código de tres direcciones: x, x@2, x@3… */
    int linea;            /* línea de la declaración */
    int nivel;            /* 0 = global, 1 = primer bloque… */
    int es_arreglo;       /* extensión G2 */
    int tamano;           /* extensión G2 */
    int es_proc;          /* extensión G4 */
    struct Simbolo *sig;          /* siguiente en el mismo ámbito */
    struct Simbolo *sig_todos;    /* siguiente en el registro de todos los símbolos */
} Simbolo;

void ts_abrir_ambito(void);
void ts_cerrar_ambito(void);
Simbolo *ts_declarar(const char *nombre, const char *tipo, int linea);   /* NULL si ya existe en este ámbito */
Simbolo *ts_buscar(const char *nombre);                                  /* NULL si no está declarado */
Simbolo *ts_declarar_proc(const char *nombre, int linea);                /* procedimientos: espacio de nombres aparte */
Simbolo *ts_buscar_proc(const char *nombre);
void ts_imprimir(void);                                                  /* mlc -s: todos los símbolos declarados */
#endif
