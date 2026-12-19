// suma de 1 a 10 y factorial de 6
entero i = 1;
entero suma = 0;
mientras (i <= 10) {
    suma = suma + i;
    i = i + 1;
}
imprimir("suma", suma);
entero f = 1;
entero k = 6;
mientras (k > 1) {
    f = f * k;
    k = k - 1;
}
imprimir("6! =", f);
