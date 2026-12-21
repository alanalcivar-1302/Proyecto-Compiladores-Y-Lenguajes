1. Por qué la lista de sentencias queda en el orden del programa
En la gramática, tanto elementos como sentencias son recursivas por la izquierda:

yacc
sentencias  : %empty                            { $$ = NULL; }
            | sentencias sentencia              { $$ = agregar($1, $2); }
            ;
La idea es:

sentencias va acumulando la lista de sentencias ya leídas.

$1 es esa lista previa.

$2 es la sentencia actual que se acaba de reconocer.

La acción semántica hace agregar($1, $2), es decir, agrega la sentencia actual al final de la lista anterior.

Como el analizador lee el programa de izquierda a derecha, la primera sentencia se agrega primero, luego la segunda, etc. Por eso el resultado es:

text
[sentencia1, sentencia2, sentencia3, ...]
y no al revés. Lo mismo ocurre con elementos:

yacc
elementos   : %empty                            { $$ = NULL; }
            | elementos elemento                { $$ = agregar($1, $2); }
            ;
y con lista_expr para los argumentos de imprimir:

yacc
lista_expr  : expr
            | lista_expr ',' expr               { $$ = agregar($1, $3); }
            ;
En todos los casos se usa recursión por la izquierda y agregar($1, $2) para conservar el orden de aparición en el fuente.

2. Qué guarda el nodo de una asignación
La regla de asignación es:

yacc
asignacion  : ID '=' expr ';'
              { $$ = nodo(N_ASIG, @1.first_line);
                $$->nombre = $1;
                $$->a = $3; }
            ;
El nodo creado guarda:

Tipo de nodo: N_ASIG.

Línea: @1.first_line, es decir, la línea del identificador ID de la izquierda.

Nombre de la variable asignada: $$->nombre = $1, donde $1 es el texto del ID.

Expresión de la derecha: $$->a = $3, donde $3 es el subárbol AST de la expresión después del =.

No guarda el signo = ni el ;, porque son delimitadores sintácticos. Tampoco guarda el lado izquierdo como una expresión completa: lo representa directamente por el nombre de la variable en nombre. El campo texto no se usa aquí para la asignación.
