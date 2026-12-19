# Bitácora · Semana 11 · E1

Grupo 3 · ICCD422 · GR2CC · 2026-B

## Qué hizo cada integrante

| Integrante | Actividad de la semana | Commits |
|---|---|---|
| Byron Silva | Creó el repositorio, subió el kit sin cambios e invitó al docente. Completó `minilang.l` (comentarios `/* */`, palabras reservadas, cadenas, operadores y errores léxicos). Hizo la captura y armó `plan.md`. | `<id>`, `<id>` |
| Alan Alcivar | Hizo commit con su nombre en `plan.md`. Revisó `minilang.l` con los programas de `pruebas/`. Ejercicios 1 a 3 del ejemplo guiado. | `<id>` |
| Michael Escobar | Hizo commit con su nombre en `plan.md`. Instaló flex y bison, compiló el kit y probó `make -C src`. Ejercicios 1 a 3 del ejemplo guiado. | `<id>` |
| Gabriel Ponce | Hizo commit con su nombre en `plan.md`. Probó los errores léxicos (carácter no válido, cadena y comentario sin cerrar). Ejercicios 1 a 3 del ejemplo guiado. | `<id>` |

## Resultado de las comprobaciones

- `make -C src limpiar && make -C src`: compila sin errores.
- `./src/mlc -p pruebas/3_errores/01_lexico.ml`: informa un error léxico en la línea 1 (`@`) y otro en la línea 3 (`$`).
- Los comentarios de varias líneas no desordenan los números de línea de los errores siguientes.

## Cambio fuera de `minilang.l`

Se agregó en `minilang.y` la regla de `imprimir ( … ) ;` y la lista de expresiones. Sin ella, Bison se detiene en la línea 2 y nunca se llega al segundo error léxico (línea 3). Es una versión mínima: la gramática completa se hace en la Semana 12.

## Uso de inteligencia artificial

Se usó Claude (Anthropic) para escribir una primera versión de las reglas de `minilang.l` y de la regla mínima de `imprimir`, y para ayudar a armar `plan.md` y esta bitácora. Después se compiló y se comprobó con las pruebas del kit. Cada integrante puede explicar las reglas entregadas.
