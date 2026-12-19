entero a = 20;
entero b = 6;
entero op = 1;
mientras (op <= 5) {
    segun (op) {
        caso 1: imprimir(a, "+", b, "=", a + b);
        caso 2: imprimir(a, "-", b, "=", a - b);
        caso 3: imprimir(a, "*", b, "=", a * b);
        caso 4: imprimir(a, "/", b, "=", a / b);
        otro: imprimir("operación desconocida");
    }
    op = op + 1;
}
