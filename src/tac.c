/* tac.c · Código de tres direcciones. */
#include <stdlib.h>
#include <string.h>
#include "comun.h"
#include "tac.h"

Instr *codigo = NULL;
int num_instr = 0;
static int capacidad = 0, temporales = 0, etiquetas = 0;

char *nuevo_temporal(void) { return formato("_t%d", ++temporales); }
char *nueva_etiqueta(void) { return formato("_L%d", ++etiquetas); }

static void poner(char *dst, const char *s) { strncpy(dst, s ? s : "", 127); dst[127] = 0; }

void emitir(TipoInstr k, const char *res, const char *a1, const char *op, const char *a2) {
    if (num_instr == capacidad) {
        capacidad = capacidad ? capacidad * 2 : 256;
        codigo = realloc(codigo, capacidad * sizeof(Instr));
    }
    Instr *i = &codigo[num_instr++];
    i->k = k;
    poner(i->res, res); poner(i->a1, a1); poner(i->a2, a2);
    strncpy(i->op, op ? op : "", 11); i->op[11] = 0;
}

void escribir_instr(FILE *f, const Instr *i) {
    switch (i->k) {
    case I_COPIA:     fprintf(f, "%s = %s\n", i->res, i->a1); break;
    case I_BIN:       fprintf(f, "%s = %s %s %s\n", i->res, i->a1, i->op, i->a2); break;
    case I_UN:        fprintf(f, "%s = %s %s\n", i->res, i->op, i->a1); break;
    case I_IR:        fprintf(f, "ir %s\n", i->a1); break;
    case I_SI:        fprintf(f, "si %s ir %s\n", i->a1, i->a2); break;
    case I_SI_FALSO:  fprintf(f, "si_falso %s ir %s\n", i->a1, i->a2); break;
    case I_ETIQUETA:  fprintf(f, "%s:\n", i->a1); break;
    case I_ESCRIBIR:  fprintf(f, "escribir %s\n", i->a1); break;
    case I_FIN_LINEA: fprintf(f, "fin_linea\n"); break;
    case I_ARREGLO:   fprintf(f, "arreglo %s %s %s\n", i->res, i->a1, i->a2); break;
    case I_LEER_IDX:  fprintf(f, "%s = %s[%s]\n", i->res, i->a1, i->a2); break;
    case I_ESC_IDX:   fprintf(f, "%s[%s] = %s\n", i->res, i->a1, i->a2); break;
    case I_PROC:      fprintf(f, "proc %s:\n", i->a1); break;
    case I_LLAMAR:    fprintf(f, "llamar %s\n", i->a1); break;
    case I_RETORNAR:  fprintf(f, "retornar\n"); break;
    case I_ALTO:      fprintf(f, "alto\n"); break;
    case I_NADA:      break;
    }
}

void escribir_codigo(FILE *f) {
    for (int k = 0; k < num_instr; k++) {
        if (codigo[k].k != I_ETIQUETA && codigo[k].k != I_PROC && codigo[k].k != I_NADA) fprintf(f, "    ");
        escribir_instr(f, &codigo[k]);
    }
}
