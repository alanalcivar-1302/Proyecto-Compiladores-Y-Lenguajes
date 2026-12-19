entero n = 0;
hacer {
    n = n + 1;
} mientras (n < 0);
imprimir("una vez", n);
entero x = 1234;
entero cifras = 0;
hacer {
    x = x / 10;
    cifras = cifras + 1;
} mientras (x != 0);
imprimir("cifras", cifras);
