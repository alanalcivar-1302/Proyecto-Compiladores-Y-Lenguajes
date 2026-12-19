/* generador.c · Análisis semántico (tipos, declaraciones, ámbitos) y generación de código de tres direcciones.
   Es una traducción dirigida por la sintaxis: cada función es la regla semántica de una construcción.
     - expr(e) devuelve los atributos sintetizados de e: su tipo y la dirección (operando) que tiene su valor.
     - la tabla de símbolos (tabla.c) hace de atributo heredado: los ámbitos se abren y cierran con los bloques.
   Reglas de tipos: las del Grupo 1 de la Semana 11 (estilo Java).

   AVANCE 2 (Semanas 13 y 14). Ya están hechos, como modelo: los literales, los identificadores,
   los operadores aritméticos (con las conversiones a_real y a_cadena), la declaración, imprimir y los bloques.
   Completen lo marcado con COMPLETAR. Escriban los errores con
       reportar("semántico", linea_sent, "mensaje", …);
   y devuelvan ERR para que la expresión no produzca más errores en cascada. */
#include <stdlib.h>
#include <string.h>
#include "comun.h"
#include "ast.h"
#include "tabla.h"
#include "tac.h"
#include "generador.h"

typedef struct { const char *tipo; char *dir; } Res;
#define ERR ((Res){"error", "0"})

static int linea_sent = 0;      /* línea de la sentencia que se está comprobando (para los mensajes) */
static int dentro_de_proc = 0;

static int es(const char *t, const char *u) { return strcmp(t, u) == 0; }
static int numerico(const char *t) { return es(t, "entero") || es(t, "real"); }

static const char *valor_inicial(const char *tipo) {
    if (es(tipo, "entero")) return "0";
    if (es(tipo, "real")) return "0.0";
    if (es(tipo, "cadena")) return "\"\"";
    return "falso";
}

/* Inserta una conversión si hace falta:  a_real x  o  a_cadena x. */
static char *convertir(const char *conv, char *dir) {
    if (!conv) return dir;
    char *t = nuevo_temporal();
    emitir(I_UN, t, dir, conv, NULL);
    return t;
}

static Res expr(Nodo *e);
static void saltar(Nodo *e, int verdad, char *L);
static void sentencias(Nodo *s);

/* ----------------------------------------------------------- expresiones */
static Res aritmetica(Nodo *e, Res a, Res b) {
    const char *op = e->texto;
    if (es(op, "+") && (es(a.tipo, "cadena") || es(b.tipo, "cadena"))) {
        char *x = convertir(es(a.tipo, "cadena") ? NULL : "a_cadena", a.dir);
        char *y = convertir(es(b.tipo, "cadena") ? NULL : "a_cadena", b.dir);
        char *t = nuevo_temporal();
        emitir(I_BIN, t, x, "+", y);
        return (Res){"cadena", t};
    }
    if (!numerico(a.tipo) || !numerico(b.tipo) || (es(op, "%") && !(es(a.tipo, "entero") && es(b.tipo, "entero")))) {
        reportar("semántico", linea_sent, "'%s' no se aplica a %s y %s", op, a.tipo, b.tipo);
        return ERR;
    }
    const char *tr = es(a.tipo, b.tipo) ? a.tipo : "real";
    char *x = convertir(es(a.tipo, tr) ? NULL : "a_real", a.dir);
    char *y = convertir(es(b.tipo, tr) ? NULL : "a_real", b.dir);
    char *t = nuevo_temporal();
    emitir(I_BIN, t, x, op, y);
    return (Res){tr, t};
}

static Res comparacion(Nodo *e, Res a, Res b) {
    /* COMPLETAR: == != < > <= >= dan logico.
       - entre dos números: si uno es entero y el otro real, convertir el entero con a_real;
       - == y != también entre dos valores del mismo tipo (cadena con cadena, logico con logico);
       - cualquier otra combinación es un error semántico.
       Emitir  t = x op y  con un temporal nuevo. */
    (void)e; (void)a; (void)b;
    return ERR;
}

static Res expr(Nodo *e) {
    switch (e->k) {
    case N_NUM:  return (Res){strchr(e->texto, '.') ? "real" : "entero", e->texto};
    case N_CAD:  return (Res){"cadena", e->texto};
    case N_BOOL: return (Res){"logico", e->texto};
    case N_ID: {
        Simbolo *s = ts_buscar(e->nombre);
        if (!s) { reportar("semántico", linea_sent, "'%s' no está declarada", e->nombre); return ERR; }
        if (s->es_arreglo) { reportar("semántico", linea_sent, "'%s' es un arreglo: falta el índice", e->nombre); return ERR; }
        return (Res){s->tipo, s->nombre_tac};
    }
    case N_INDICE:
        /* COMPLETAR (solo el Grupo 2): v[i]. v debe ser un arreglo y el índice entero;
           emitir  t = v[i]  con emitir(I_LEER_IDX, t, nombre_tac, NULL, i.dir). */
        return ERR;
    case N_UNARIO:
        /* COMPLETAR: '-' solo con números (el tipo no cambia) y '!' solo con logico. Emitir  t = op x. */
        return ERR;
    case N_BINARIO: {
        const char *op = e->texto;
        if (es(op, "&&") || es(op, "||")) {
            /* COMPLETAR: el valor de && y || se calcula con saltos (cortocircuito), usando saltar():
                   saltar(e, 0, Lf);  t = verdadero;  ir Lfin;  Lf:  t = falso;  Lfin:      */
            return ERR;
        }
        Res a = expr(e->a), b = expr(e->b);
        if (es(a.tipo, "error") || es(b.tipo, "error")) return ERR;
        if (strchr("+-*/%", op[0]) && op[1] == 0) return aritmetica(e, a, b);
        return comparacion(e, a, b);
    }
    default:
        return ERR;
    }
}

/* Salta a L si el valor de e es igual a 'verdad'; si no, sigue con la instrucción siguiente.
   && y || se traducen con saltos: no se evalúa el segundo operando si el primero ya decide. */
static void saltar(Nodo *e, int verdad, char *L) {
    /* COMPLETAR (Semana 13, Aho et al. sección 6.6):
       - e es && o ||: generar los saltos de cada operando sin calcular un valor; por ejemplo, para
         a && b con verdad = 0:  saltar(a, 0, L); saltar(b, 0, L);   (si a es falso ya no se evalúa b).
         Piensen los cuatro casos (&& o ||, verdad 0 o 1); dos de ellos necesitan una etiqueta nueva.
       - e es !x: saltar(x, !verdad, L).
       - en otro caso: calcular r = expr(e), comprobar que sea logico y emitir
             si r.dir ir L        (verdad = 1)     o     si_falso r.dir ir L    (verdad = 0). */
    (void)e; (void)verdad; (void)L;
}

/* ----------------------------------------------------------- sentencias */
static char *asignable(const char *destino, Res r, const char *nombre) {
    if (es(r.tipo, "error")) return NULL;
    if (es(destino, r.tipo)) return r.dir;
    if (es(destino, "real") && es(r.tipo, "entero")) return convertir("a_real", r.dir);
    reportar("semántico", linea_sent, "no se puede asignar %s a '%s' (%s)", r.tipo, nombre, destino);
    return NULL;
}

static void bloque(Nodo *b) {
    ts_abrir_ambito();
    sentencias(b->a);
    ts_cerrar_ambito();
}

static void asignacion(Nodo *s) {
    /* COMPLETAR: x = e. La variable debe estar declarada (y no ser un arreglo); el valor debe poder
       asignarse a su tipo (use asignable); emitir  nombre_tac = dirección.
       Grupo 2: si s->k es N_ASIG_IDX, es  v[i] = e  (emitir(I_ESC_IDX, nombre_tac, i.dir, NULL, valor)). */
    (void)s;
}

static void sentencia(Nodo *s) {
    linea_sent = s->linea;
    switch (s->k) {
    case N_DECL: {
        char *x = NULL;
        Res r = s->a ? expr(s->a) : (Res){s->texto, (char *)valor_inicial(s->texto)};
        x = asignable(s->texto, r, s->nombre);
        Simbolo *v = ts_declarar(s->nombre, s->texto, s->linea);
        if (!v) { reportar("semántico", linea_sent, "'%s' ya está declarada en este bloque", s->nombre); return; }
        if (x) emitir(I_COPIA, v->nombre_tac, x, NULL, NULL);
        break;
    }
    case N_DECL_ARR:
        /* COMPLETAR (solo el Grupo 2): declarar, marcar es_arreglo y tamano, y emitir
           emitir(I_ARREGLO, nombre_tac, formato("%d", tamaño), NULL, valor_inicial(tipo)). */
        break;
    case N_ASIG:
    case N_ASIG_IDX:
        asignacion(s);
        break;
    case N_SI:
        /* COMPLETAR:  saltar(cond, 0, Lf); bloque; [ir Lfin;] Lf: [bloque sino; Lfin:] */
        break;
    case N_MIENTRAS:
        /* COMPLETAR:  Lini: saltar(cond, 0, Lfin); bloque; ir Lini; Lfin: */
        break;
    case N_IMPRIMIR:
        for (Nodo *a = s->a; a; a = a->sig) {
            Res r = expr(a);
            if (!es(r.tipo, "error")) emitir(I_ESCRIBIR, NULL, r.dir, NULL, NULL);
        }
        emitir(I_FIN_LINEA, NULL, NULL, NULL, NULL);
        break;
    /* COMPLETAR (extensión de su grupo):
       Grupo 1: N_PARA (a = inicio, b = condición, c = paso, d = bloque) y N_HACER (a = bloque, b = condición).
       Grupo 3: N_SEGUN (a = expresión entera, b = lista de N_CASO; valor, es_otro, a = bloque).
       Grupo 4: N_LLAMAR (el procedimiento debe estar declarado: ts_buscar_proc) y N_RETORNAR
                (solo dentro de un procedimiento: variable dentro_de_proc).
       Los errores de la condición de un ciclo se informan en la línea donde empieza la sentencia. */
    default:
        break;
    }
}

static void sentencias(Nodo *s) {
    for (; s; s = s->sig) sentencia(s);
}

void generar_programa(Nodo *programa) {
    /* Los procedimientos se generan en su lugar (para que vean las variables globales declaradas antes)
       y después se mueven al final, detrás de 'alto'. */
    Instr *procs = NULL;
    int nprocs = 0;
    for (Nodo *e = programa->a; e; e = e->sig) {
        if (e->k != N_PROC) { sentencia(e); continue; }
        linea_sent = e->linea;
        int inicio = num_instr;
        emitir(I_PROC, NULL, e->nombre, NULL, NULL);
        dentro_de_proc = 1;
        bloque(e->a);
        dentro_de_proc = 0;
        emitir(I_RETORNAR, NULL, NULL, NULL, NULL);
        if (!ts_declarar_proc(e->nombre, e->linea))
            reportar("semántico", e->linea, "el procedimiento '%s' ya está declarado", e->nombre);
        int n = num_instr - inicio;
        procs = realloc(procs, (nprocs + n) * sizeof(Instr));
        memcpy(procs + nprocs, codigo + inicio, n * sizeof(Instr));
        nprocs += n;
        num_instr = inicio;
    }
    if (nprocs) {
        emitir(I_ALTO, NULL, NULL, NULL, NULL);
        for (int k = 0; k < nprocs; k++) {
            emitir(I_NADA, NULL, NULL, NULL, NULL);
            codigo[num_instr - 1] = procs[k];
        }
    }
}
