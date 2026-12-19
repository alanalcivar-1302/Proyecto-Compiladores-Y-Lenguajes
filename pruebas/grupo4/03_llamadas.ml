entero x = 1;
procedimiento doblar() {
    x = x * 2;
}
procedimiento doblar_tres_veces() {
    entero k = 0;
    mientras (k < 3) {
        doblar();
        k = k + 1;
    }
}
doblar_tres_veces();
imprimir(x);
doblar_tres_veces();
imprimir(x);
