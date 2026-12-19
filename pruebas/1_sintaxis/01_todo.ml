// Un programa con todas las construcciones de MiniLang
entero n = 10;
real x;
cadena s = "texto con espacios";
logico b = verdadero;
x = 2.5 * (n - 3) / 4.0;
si (n > 5 && !b || n == 10) {
    imprimir("rama si", n);
} sino {
    si (x >= 1.0) {
        imprimir("rama anidada");
    }
}
mientras (n != 0) {
    n = n - 1;
}
imprimir(s, x, -n, n % 3);
