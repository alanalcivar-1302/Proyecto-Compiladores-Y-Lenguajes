// máximo común divisor por el algoritmo de Euclides
entero a = 1071;
entero b = 462;
mientras (b != 0) {
    entero r = a % b;
    a = b;
    b = r;
}
imprimir("mcd", a);
