entero datos[6];
datos[0] = 7; datos[1] = -2; datos[2] = 15; datos[3] = 4; datos[4] = 15; datos[5] = 0;
entero i = 0;
entero suma = 0;
entero maximo = datos[0];
mientras (i < 6) {
    suma = suma + datos[i];
    si (datos[i] > maximo) {
        maximo = datos[i];
    }
    i = i + 1;
}
imprimir("suma", suma, "máximo", maximo);
