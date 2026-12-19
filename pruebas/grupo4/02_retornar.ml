entero n = 7;
cadena resultado = "";
procedimiento clasificar() {
    si (n < 0) {
        resultado = "negativo";
        retornar;
    }
    si (n % 2 == 0) {
        resultado = "par";
        retornar;
    }
    resultado = "impar";
}
clasificar();
imprimir(n, resultado);
n = -3;
clasificar();
imprimir(n, resultado);
n = 10;
clasificar();
imprimir(n, resultado);
