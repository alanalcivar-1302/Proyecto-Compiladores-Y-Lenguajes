# Especificación del compilador de MiniLang · Proyecto final ICCD422

Este documento es la referencia del proyecto. Si algo no está claro, mandan las pruebas de `pruebas/`
y lo que hace `mvt.py`; consulten con el docente antes de inventar una regla.

## 1. El lenguaje

MiniLang es el lenguaje de las Semanas 7 a 11.

```
// comentario hasta el fin de la línea
entero n = 10;            real x;           cadena s = "hola";        logico b = verdadero;
n = n + 1;
si (n > 5 && b) { imprimir("grande", n); } sino { imprimir("pequeño"); }
mientras (n > 0) { n = n - 1; }
imprimir(s, x, -n, n % 3);
```

* **Tipos:** `entero`, `real`, `cadena`, `logico`. Una variable declarada sin valor empieza en `0`, `0.0`, `""` o `falso`.
* **Literales:** `12`, `2.5` (con punto: real), `"texto"` (en una sola línea), `verdadero`, `falso`.
* **Identificadores:** una letra y después letras, dígitos o `_`.
* **Palabras reservadas** (para todos los grupos, aunque no usen la extensión): `entero real cadena logico si sino mientras imprimir verdadero falso para hacer segun caso otro procedimiento retornar`.
* **Precedencia**, de menor a mayor (como en C): `||` · `&&` · `== !=` · `< > <= >=` · `+ -` · `* / %` · `! -` (unarios). Los binarios asocian por la izquierda.
* **Bloques:** `{ … }` en `si`, `sino` y `mientras` son obligatorios. Cada bloque abre un **ámbito**: una variable declarada adentro no existe afuera y puede ocultar a otra de afuera con el mismo nombre.

## 2. Reglas semánticas (tipos: política del Grupo 1 de la Semana 11)

| Construcción | Regla |
|---|---|
| `+ - * /` | Entre números. entero con entero da entero (la división trunca hacia cero); si hay un real, da real y el entero se convierte con `a_real`. |
| `%` | Solo entero con entero. |
| `+` con una cadena | Si un lado es cadena, concatena; el otro lado se convierte con `a_cadena`. |
| `< > <= >=` | Entre números (con `a_real` si se mezclan). Dan logico. |
| `== !=` | Entre números (con `a_real` si se mezclan) o entre dos valores del mismo tipo. Dan logico. |
| `&& \|\| !` | Solo logico. `&&` y `\|\|` se evalúan en **cortocircuito**: si el primer operando decide, el segundo no se evalúa. |
| `-x` | Solo números. |
| Asignación e inicialización | Mismo tipo, o real ← entero (con `a_real`). |
| Condición de `si`, `mientras` (y de las extensiones) | logico. |
| `imprimir` | Cualquier tipo. |
| Variables | Deben estar declaradas antes de usarse; no se puede declarar dos veces el mismo nombre en el mismo bloque. |

## 3. Uso del compilador

```
make -C src                          compila el compilador (src/mlc)
./src/mlc programa.ml                genera programa.tac
./src/mlc programa.ml -o salida.tac
./src/mlc programa.ml -O             genera el código optimizado
./src/mlc programa.ml -s             además imprime la tabla de símbolos
./src/mlc programa.ml -a             además imprime el árbol sintáctico
./src/mlc programa.ml -p             solo análisis léxico y sintáctico
python3 mvt.py salida.tac            ejecuta el código de tres direcciones
python3 mvt.py salida.tac --contar   además cuenta las instrucciones ejecutadas
```

## 4. Errores

Cada error se escribe en la **salida de errores** (stderr), en una línea, con este formato:

```
ERROR léxico línea 3: carácter no válido '@'
ERROR sintáctico línea 5: syntax error, unexpected ';'
ERROR semántico línea 7: 'x' no está declarada
```

* Las pruebas comparan **la clase y la línea**; el texto del mensaje es libre.
* **Léxicos:** carácter no válido y cadena sin cerrar. El análisis continúa.
* **Sintácticos:** la línea es la del token donde Bison detecta el error. Con la recuperación de errores (Semana 15) se informan **todos** los errores sintácticos del programa, no solo el primero.
* **Semánticos:** se informan con la **línea donde empieza la sentencia** que tiene el error (en `hacer { … } mientras (c);` es la línea de `hacer`). Se informan todos. Una expresión que ya tuvo un error no produce más errores (tipo `error`).
* Si hay errores léxicos o sintácticos, no se hace el análisis semántico. Si hay cualquier error, no se genera el `.tac` y `mlc` termina con código 1.

## 5. Código de tres direcciones (lo que lee `mvt.py`)

```
x = y                    copia                      ir L                saltar a L
x = y op z               op: + - * / % == != < > <= >=     si x ir L           saltar si x es verdadero
x = op y                 op: - ! a_real a_cadena    si_falso x ir L     saltar si x es falso
L:                       etiqueta                   escribir x          agregar x a la línea de salida
fin_linea                imprimir la línea          alto                terminar
```

* Operandos: variables, temporales y constantes (`12`, `2.5`, `"texto"`, `verdadero`, `falso`).
* **Temporales** `_t1, _t2, …` y **etiquetas** `_L1, _L2, …` (empiezan con `_` para no chocar con los nombres del programa).
* **Nombres únicos:** la primera declaración de `x` en el programa se llama `x` en el TAC; las siguientes, en cualquier ámbito, `x@2`, `x@3`… (así un bloque puede ocultar una variable).
* `imprimir(a, b)` se traduce como `escribir a` · `escribir b` · `fin_linea`.
* `&&` y `||` **no** existen en el TAC: se traducen con saltos.
* `tac.c` ya imprime cada instrucción en este formato: usen `emitir(…)` y no escriban el texto a mano.

Ejemplo (`ejemplos/ejemplo.ml` → `ejemplos/ejemplo.tac`):

```
si (b != 0 && a / b > 1) { … }        _t11 = b != 0
                                      si_falso _t11 ir _L11
                                      _t12 = a / b
                                      _t13 = _t12 > 1
                                      si_falso _t13 ir _L11
```

## 6. Optimización (`-O`)

El programa optimizado debe imprimir **exactamente lo mismo** y ejecutar **menos instrucciones**. Como mínimo:

1. Plegado de constantes: `x = 60 * 60` → `x = 3600` (sin plegar una división para cero).
2. Propagación de constantes y de copias dentro de cada bloque básico.
3. Simplificaciones algebraicas: `x + 0`, `x - 0`, `x * 1`, `x / 1`.
4. Saltos con condición constante: `si_falso falso ir L` → `ir L`; `si_falso verdadero ir L` → nada.
5. Código muerto: temporales que no se usan, código inalcanzable después de `ir` o `alto`, saltos a la instrucción siguiente, etiquetas sin uso, y `_t = a + b; x = _t` → `x = a + b`.

`probar.py` exige, en cada programa de `pruebas/4_optimizacion`, una reducción mínima de las instrucciones ejecutadas respecto de su propio código sin `-O` (archivo `.reduccion`, en %).

## 7. Extensión de cada grupo

| Grupo | Extensión | Sintaxis | Reglas |
|---|---|---|---|
| 1 | Ciclos `para` y `hacer` | `para (i = 0; i < n; i = i + 1) { … }` · `hacer { … } mientras (c);` | Inicio y paso son asignaciones a variables ya declaradas; la condición es logico. `hacer` ejecuta el bloque al menos una vez. |
| 2 | Arreglos | `entero v[10];` · `v[i] = e;` · `… v[i] …` | Tamaño: entero positivo. Índice: entero. Los elementos empiezan con el valor inicial del tipo. `v` sin índice es un error. TAC: `arreglo v 10 0`, `x = v[i]`, `v[i] = x` (fuera de rango: error en ejecución). |
| 3 | Selección múltiple | `segun (e) { caso 1: … caso 2: … otro: … }` | `e` es entero; los casos son constantes enteras distintas; `otro` es opcional y va al final. Sin «caída»: al terminar un caso se sale del `segun`. Cada caso es un bloque (ámbito propio). |
| 4 | Procedimientos | `procedimiento nombre() { … }` · `nombre();` · `retornar;` | Sin parámetros, solo en el nivel principal del programa; ven las variables globales declaradas antes. Se llaman solo después de declararlos (sin recursión). `retornar` solo dentro de un procedimiento. TAC: el programa principal termina con `alto`; después, `proc nombre:` … `retornar`; la llamada es `llamar nombre`. |

## 8. Lo que ya viene hecho en el kit

`main.c`, `Makefile`, `ast.h/ast.c` (árbol), `tac.h/tac.c` (instrucciones, temporales, etiquetas, impresión),
`tabla.h` (interfaz de la tabla de símbolos), `mvt.py` y `probar.py`. Ustedes completan lo marcado con `COMPLETAR` en
`minilang.l`, `minilang.y`, `tabla.c`, `generador.c` y `optimizador.c`. Pueden cambiar cualquier archivo si lo
explican en el informe, pero el formato de los errores, del `.tac` y las opciones de `mlc` deben quedar iguales.
