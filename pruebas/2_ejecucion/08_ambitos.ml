entero x = 1;
si (x > 0) {
    entero x = 2;
    imprimir("dentro", x);
    si (verdadero) {
        real x = 3.5;
        imprimir("más adentro", x);
    }
    x = x + 10;
    imprimir("dentro", x);
}
imprimir("fuera", x);
