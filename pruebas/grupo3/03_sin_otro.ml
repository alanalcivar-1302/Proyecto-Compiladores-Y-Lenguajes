entero n = 0;
mientras (n < 4) {
    segun (n % 3) {
        caso 0:
            imprimir(n, "múltiplo de 3");
        caso 2:
            entero doble = n * 2;
            imprimir(n, "deja residuo 2; doble", doble);
    }
    n = n + 1;
}
