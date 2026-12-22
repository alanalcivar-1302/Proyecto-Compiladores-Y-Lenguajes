# Notas de E2 - Michael 

Parte revisada: si / sino / sino si y la extension segun en minilang.y.

-Queda guardado en $$->c->a. Básicamente se crea un nodo N_BLOQUE en $$->c y ahí adentro meten el segundo si. 
Así toda rama sino siempre tiene la misma forma (un bloque), ya sea que venga con { } o con otro si.

-Porque no dejan espacio para adivinar. Como siempre tienes que usar { ... }, 
queda clarito a qué si le pertenece cada sino: si va antes del } es del interno, y si va después, del externo. Cero ambigüedad para Bison.

-Usa el mismo nodo N_CASO, pero en vez de guardar un número en valor, le activa la bandera es_otro = 1 (y sus sentencias igual van en un N_BLOQUE). 
Va al final porque la gramática lo deja fuera de casos, así garantiza que solo haya uno y siempre último; además tiene lógica,
porque es el respaldo que corre solo si ningún caso de arriba coincidió.
