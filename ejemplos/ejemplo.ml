entero a = 3;
entero b = 0;
logico p = a > 2 && b == 0;
logico q = a < 2 || b != 0;
imprimir(p, q, !p, !(p && q), p || q);
si (b != 0 && a / b > 1) {
    imprimir("no debe imprimirse");
} sino {
    imprimir("cortocircuito con &&");
}
si (b == 0 || a / b > 1) {
    imprimir("cortocircuito con ||");
}
