entero a[5];
a[0] = 5; a[1] = 3; a[2] = 8; a[3] = 1; a[4] = 4;
entero i = 0;
mientras (i < 4) {
    entero j = 0;
    mientras (j < 4 - i) {
        si (a[j] > a[j + 1]) {
            entero t = a[j];
            a[j] = a[j + 1];
            a[j + 1] = t;
        }
        j = j + 1;
    }
    i = i + 1;
}
imprimir(a[0], a[1], a[2], a[3], a[4]);
