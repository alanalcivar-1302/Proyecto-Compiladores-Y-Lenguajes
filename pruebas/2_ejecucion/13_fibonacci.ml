entero a = 0;
entero b = 1;
entero i = 0;
cadena s = "";
mientras (i < 12) {
    s = s + a + " ";
    entero t = a + b;
    a = b;
    b = t;
    i = i + 1;
}
imprimir(s);
