// números primos menores que 30
entero n = 2;
cadena lista = "";
mientras (n < 30) {
    entero d = 2;
    logico primo = verdadero;
    mientras (d * d <= n && primo) {
        si (n % d == 0) {
            primo = falso;
        }
        d = d + 1;
    }
    si (primo) {
        lista = lista + n + " ";
    }
    n = n + 1;
}
imprimir(lista);
