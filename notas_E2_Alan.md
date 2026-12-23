# Notas de E2 - Alan
Parte revisada: precedencia y asociatividad de expresiones en minilang.y.
- La multiplicación tiene más prioridad que la suma porque su %left está declarado más abajo, así 2 + 3 * 4 da 14.
- %prec UMENOS le da al signo negativo más prioridad que a la multiplicación, así -a * b niega primero a.
- Revisé que la gramática no tiene conflictos con bison -Wall.
