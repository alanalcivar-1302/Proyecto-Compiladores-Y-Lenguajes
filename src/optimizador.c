/* optimizador.c · Optimizaciones sobre el código de tres direcciones.
   1. Propagación de constantes y de copias dentro de cada bloque básico.
   2. Plegado de constantes (calcular en compilación las operaciones con operandos constantes)
      y simplificaciones algebraicas (x + 0, x * 1, x / 1, x - 0).
   3. Saltos condicionales con condición constante: se vuelven 'ir' o desaparecen.
   4. Eliminación de código muerto: temporales que nunca se usan, código inalcanzable después de
      'ir', 'retornar' o 'alto', saltos a la instrucción siguiente y etiquetas que nadie usa;
      un temporal que solo se copia a una variable se reemplaza por la variable (_t = a + b; x = _t → x = a + b).
   Se repiten las pasadas mientras alguna cambie algo. Las instrucciones borradas quedan como I_NADA.

   SEMANA 14. Ya están hechas las utilidades y el ciclo de optimizar(). Completen lo marcado con COMPLETAR.
   Regla de oro: el programa optimizado debe imprimir EXACTAMENTE lo mismo que sin -O. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "comun.h"
#include "tac.h"
#include "optimizador.h"

/* ----------------------------------------------------------- utilidades */
static int es_entero(const char *s) { if (*s == '-') s++; if (!*s) return 0; for (; *s; s++) if (!isdigit((unsigned char)*s)) return 0; return 1; }
static int es_real(const char *s) { return !es_entero(s) && (isdigit((unsigned char)s[0]) || (s[0] == '-' && isdigit((unsigned char)s[1]))) && strchr(s, '.') && !strchr(s, 'e'); }
static int es_cad(const char *s) { return s[0] == '"'; }
static int es_bool(const char *s) { return strcmp(s, "verdadero") == 0 || strcmp(s, "falso") == 0; }
static int es_const(const char *s) { return *s && (es_entero(s) || es_real(s) || es_cad(s) || es_bool(s)); }
static int es_temporal(const char *s) { return s[0] == '_' && s[1] == 't'; }
static const char *logico(int v) { return v ? "verdadero" : "falso"; }

static void real_a_texto(double d, char *out) {           /* el formato debe volver a leerse como real */
    snprintf(out, 128, "%.17g", d);
    char *p = out; if (*p == '-') p++;
    if (!strchr(out, '.') && !strchr(out, 'e') && isdigit((unsigned char)*p)) strcat(out, ".0");
}

static void borrar(Instr *i) { i->k = I_NADA; }
static void a_copia(Instr *i, const char *v) { char t[128]; strcpy(t, v); i->k = I_COPIA; strcpy(i->a1, t); i->a2[0] = 0; i->op[0] = 0; }

/* Calcula a op b con constantes. Devuelve 1 y deja el resultado en out, o 0 si no se puede (o no conviene). */
static int plegar_bin(const char *op, const char *a, const char *b, char *out) {
    if (es_entero(a) && es_entero(b) && (op[0] == '+' || op[0] == '-' || op[0] == '*') && !op[1]) {   /* modelo */
        long long x = atoll(a), y = atoll(b);
        long long r = op[0] == '+' ? x + y : op[0] == '-' ? x - y : x * y;
        snprintf(out, 128, "%lld", r);
        return 1;
    }
    /* COMPLETAR: / y % entre enteros (sin plegar si el divisor es 0: en ejecución debe salir el error);
       + - * / entre reales (use real_a_texto); comparaciones; == y != entre cadenas o logicos;
       + entre dos cadenas (concatenar quitando las comillas del medio). Devolver 0 si no se puede. */
    return 0;
}

static int plegar_un(const char *op, const char *a, char *out) {
    /* COMPLETAR: - con entero o real, ! con logico, a_real con entero, a_cadena con entero o logico. */
    (void)op; (void)a; (void)out;
    return 0;
}

/* ----------------------------------------------------------- 1, 2 y 3: dentro de cada bloque básico */
#define MAXV 512
static char clave[MAXV][128], valor[MAXV][128];
static int nv;

static void olvidar(const char *x) {             /* x cambió: se borra lo que se sabía de x y lo que dependía de x */
    for (int k = 0; k < nv; k++)
        if (strcmp(clave[k], x) == 0 || strcmp(valor[k], x) == 0) { strcpy(clave[k], clave[nv - 1]); strcpy(valor[k], valor[nv - 1]); nv--; k--; }
}

static int sustituir(char *op) {                 /* reemplaza un operando por su constante o su copia */
    for (int k = 0; k < nv; k++)
        if (strcmp(clave[k], op) == 0) { strcpy(op, valor[k]); return 1; }
    return 0;
}

static int inicia_bloque(const Instr *i) { return i->k == I_ETIQUETA || i->k == I_PROC; }
static int termina_bloque(const Instr *i) {
    return i->k == I_IR || i->k == I_SI || i->k == I_SI_FALSO || i->k == I_LLAMAR || i->k == I_RETORNAR || i->k == I_ALTO;
}

static int pasada_local(void) {
    int cambios = 0;
    nv = 0;
    for (int k = 0; k < num_instr; k++) {
        Instr *i = &codigo[k];
        if (inicia_bloque(i)) nv = 0;
        /* COMPLETAR:
           1. Reemplazar los operandos que se leen (a1, a2 según el tipo de instrucción) con sustituir().
           2. Si una I_BIN o I_UN quedó con operandos constantes y se puede plegar: a_copia(i, resultado).
              Simplificaciones: x + 0, x - 0, 0 + x, x * 1, 1 * x, x / 1  →  a_copia(i, x).
           3. si / si_falso con condición constante: se vuelve I_IR o se borra (borrar(i)).
           4. Aprender lo que define la instrucción: para I_COPIA, olvidar(res) y guardar res → a1 en
              clave/valor; para I_BIN, I_UN e I_LEER_IDX, solo olvidar(res).
           Sumar 1 a cambios por cada cambio. */
        if (termina_bloque(i)) nv = 0;
    }
    return cambios;
}

/* ----------------------------------------------------------- 4: código muerto */
static int usos(const char *x) {
    int n = 0;
    for (int k = 0; k < num_instr; k++) {
        Instr *i = &codigo[k];
        switch (i->k) {
        case I_COPIA: case I_UN: case I_ESCRIBIR: case I_SI: case I_SI_FALSO: n += strcmp(i->a1, x) == 0; break;
        case I_BIN: case I_ESC_IDX: n += (strcmp(i->a1, x) == 0) + (strcmp(i->a2, x) == 0); break;
        case I_LEER_IDX: n += strcmp(i->a2, x) == 0; break;
        default: break;
        }
    }
    return n;
}

static int etiqueta_usada(const char *L) {
    for (int k = 0; k < num_instr; k++) {
        Instr *i = &codigo[k];
        if ((i->k == I_IR && strcmp(i->a1, L) == 0) || ((i->k == I_SI || i->k == I_SI_FALSO) && strcmp(i->a2, L) == 0)) return 1;
    }
    return 0;
}

static int siguiente(int k) { for (k++; k < num_instr && codigo[k].k == I_NADA; k++); return k; }

static int pasada_muerto(void) {
    int cambios = 0;
    for (int k = 0; k < num_instr; k++) {
        Instr *i = &codigo[k];
        (void)i;
        /* COMPLETAR (borrar con borrar(i) y sumar 1 a cambios):
           - una definición de un temporal que nadie usa (usos(res) == 0), salvo / y % que puedan fallar e I_LEER_IDX;
           - x = x;
           - una etiqueta que nadie usa (etiqueta_usada);
           - un ir / si / si_falso que salta a la instrucción siguiente (use siguiente(k));
           - lo que viene después de ir, retornar o alto hasta la próxima etiqueta o proc (inalcanzable);
           - _t = a + b; x = _t  (el temporal solo se usa ahí)  →  x = a + b. */
    }
    return cambios;
}

void optimizar(void) {
    for (int vuelta = 0; vuelta < 50; vuelta++) {
        int c = pasada_local();
        c += pasada_muerto();
        if (!c) break;
    }
}
