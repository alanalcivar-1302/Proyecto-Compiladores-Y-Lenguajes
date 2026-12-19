entero i;
entero j;
para (i = 1; i <= 3; i = i + 1) {
    cadena fila = "";
    para (j = 1; j <= i; j = j + 1) {
        fila = fila + "*";
    }
    imprimir(fila);
}
