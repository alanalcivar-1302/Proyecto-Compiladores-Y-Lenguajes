entero dia = 3;
segun (dia) {
    caso 1: imprimir("lunes");
    caso 2: imprimir("martes");
    caso 3: imprimir("miércoles");
    otro: imprimir("otro día");
}
segun (dia + 4) {
    caso 1: imprimir("uno");
    otro: imprimir("ninguno", dia + 4);
}
