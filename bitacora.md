# Bitácora · Semana 11 · E1

Grupo 3 · ICCD422 · GR2CC · 2026-B

## Qué hizo cada integrante

| Integrante | Actividad de la semana | Commits |
|---|---|---|
| Byron Silva | Subió el kit original sin cambios. Completó `minilang.l` (comentarios `/* */`, palabras reservadas, cadenas, operadores y errores léxicos). Hizo `plan.md`, esta bitácora y la captura. Armó la entrega. | `5112e5e`, `a1fffa9` |
| Alan Alcivar | Creó el repositorio del grupo y se agregó a `plan.md`. | `ba886f9`, `bd9b047` |
| Michael Escobar | Corrigió el formato del encabezado de `README.md`. | `4254bfd` |
| Gabriel Ponce | Sin participación registrada esta semana. Sin commits. | Ninguno |

## Resultado de las comprobaciones

- `make -C src limpiar && make -C src`: compila sin errores.
- `./src/mlc -p pruebas/3_errores/01_lexico.ml`: informa un error léxico en la línea 1 (`@`) y otro en la línea 3 (`$`).
- Los comentarios de varias líneas no desordenan los números de línea de los errores siguientes.

## Cambio fuera de `minilang.l`

Se agregó en `minilang.y` la regla de `imprimir ( … ) ;` y la lista de expresiones. Sin ella, Bison se detiene en la línea 2 y nunca se llega al segundo error léxico (línea 3). Es una versión mínima: la gramática completa se hace en la Semana 12.

## Uso de inteligencia artificial

Se usó Claude (Anthropic) para escribir una primera versión de las reglas de `minilang.l` y de la regla mínima de `imprimir`, y para ayudar a armar `plan.md` y esta bitácora. Después se compiló y se comprobó con las pruebas del kit. Cada integrante puede explicar las reglas entregadas.