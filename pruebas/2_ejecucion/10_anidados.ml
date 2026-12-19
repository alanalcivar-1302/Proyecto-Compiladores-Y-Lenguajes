// tabla de multiplicar del 1 al 3, solo los productos impares
entero i = 1;
mientras (i <= 3) {
    entero j = 1;
    cadena fila = "";
    mientras (j <= 3) {
        si ((i * j) % 2 == 1) {
            fila = fila + (i * j) + " ";
        } sino {
            fila = fila + "- ";
        }
        j = j + 1;
    }
    imprimir(fila);
    i = i + 1;
}
