/* tac.h · Código de tres direcciones: representación en memoria, temporales, etiquetas e impresión. */
#ifndef TAC_H
#define TAC_H
#include <stdio.h>

typedef enum {
    I_COPIA,      /* res = a1                     */
    I_BIN,        /* res = a1 op a2               */
    I_UN,         /* res = op a1   (op: - ! a_real a_cadena) */
    I_IR,         /* ir a1                        */
    I_SI,         /* si a1 ir a2                  */
    I_SI_FALSO,   /* si_falso a1 ir a2            */
    I_ETIQUETA,   /* a1:                          */
    I_ESCRIBIR,   /* escribir a1                  */
    I_FIN_LINEA,  /* fin_linea                    */
    I_ARREGLO,    /* arreglo res a1 a2   (nombre, tamaño, valor inicial) */
    I_LEER_IDX,   /* res = a1[a2]                 */
    I_ESC_IDX,    /* res[a1] = a2                 */
    I_PROC,       /* proc a1:                     */
    I_LLAMAR,     /* llamar a1                    */
    I_RETORNAR,   /* retornar                     */
    I_ALTO,       /* alto                         */
    I_NADA        /* instrucción borrada por el optimizador (no se imprime) */
} TipoInstr;

typedef struct {
    TipoInstr k;
    char op[12];
    char res[128], a1[128], a2[128];
} Instr;

extern Instr *codigo;     /* el programa: codigo[0..num_instr-1] */
extern int num_instr;

char *nuevo_temporal(void);     /* _t1, _t2, … */
char *nueva_etiqueta(void);     /* _L1, _L2, … */
void emitir(TipoInstr k, const char *res, const char *a1, const char *op, const char *a2);
void escribir_instr(FILE *f, const Instr *i);
void escribir_codigo(FILE *f);  /* imprime todo el programa en el formato de mvt.py */
#endif
