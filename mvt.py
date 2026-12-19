#!/usr/bin/env python3
"""mvt.py · Máquina virtual de tres direcciones de MiniLang · Proyecto final ICCD422.

Ejecuta el código de tres direcciones (archivo .tac) que genera su compilador.

Uso:  python3 mvt.py programa.tac             ejecuta el programa
      python3 mvt.py programa.tac --contar    ejecuta y además informa cuántas instrucciones se ejecutaron

Formato (una instrucción por línea; las líneas vacías y las que empiezan con # se ignoran):
    x = y                       copia (y: variable, temporal o constante)
    x = y op z                  op: + - * / % == != < > <= >=
    x = op y                    op: - ! a_real a_cadena
    ir L                        salto incondicional
    si x ir L                   salta si x es verdadero
    si_falso x ir L             salta si x es falso
    L:                          etiqueta
    escribir x                  agrega x a la línea de salida
    fin_linea                   imprime la línea (valores separados por un espacio)
    arreglo v N valor           crea el arreglo v con N elementos iguales a valor   (extensión G2)
    x = v[i]      v[i] = x      lee o escribe un elemento                            (extensión G2)
    proc nombre:                inicio de un procedimiento                            (extensión G4)
    llamar nombre               llama al procedimiento
    retornar                    vuelve al punto de la llamada
    alto                        termina el programa

Constantes: 12 (entero), 2.5 (real), "texto" (cadena), verdadero, falso (logico).
Nombres: variables y temporales; los temporales se escriben _t1, _t2…; las etiquetas, _L1, _L2…
Semántica: entero / entero trunca hacia cero (como C y Java); % toma el signo del dividendo;
+ entre cadenas concatena; a_real convierte un entero en real; a_cadena convierte cualquier valor en cadena.
"""
import re
import sys

NOMBRE = r"[A-Za-z_][A-Za-z0-9_@]*"
CONST = r'-?\d+\.\d+|-?\d+|"[^"]*"|verdadero|falso'
OPER = rf"(?:{CONST}|{NOMBRE})"
BINOPS = ["==", "!=", "<=", ">=", "<", ">", "+", "-", "*", "/", "%"]
UNOPS = ["a_real", "a_cadena", "-", "!"]


class ErrorMVT(Exception):
    pass


def fmt(v):
    if isinstance(v, bool):
        return "verdadero" if v else "falso"
    if isinstance(v, float):
        return repr(v)
    return str(v)


def es_const(s):
    return re.fullmatch(CONST, s) is not None


def constante(s):
    if s == "verdadero":
        return True
    if s == "falso":
        return False
    if s.startswith('"'):
        return s[1:-1]
    if "." in s:
        return float(s)
    return int(s)


def cargar(texto):
    instr, etiquetas = [], {}
    for n, linea in enumerate(texto.splitlines(), 1):
        s = linea.strip()
        if not s or s.startswith("#"):
            continue
        m = None
        if re.fullmatch(rf"({NOMBRE}):", s):
            etiquetas[s[:-1]] = len(instr); continue
        if (m := re.fullmatch(rf"proc ({NOMBRE}):", s)):
            etiquetas["proc " + m.group(1)] = len(instr); instr.append(("proc", m.group(1), n)); continue
        if (m := re.fullmatch(rf"ir ({NOMBRE})", s)):
            instr.append(("ir", m.group(1), n)); continue
        if (m := re.fullmatch(rf"(si|si_falso) ({OPER}) ir ({NOMBRE})", s)):
            instr.append((m.group(1), m.group(2), m.group(3), n)); continue
        if (m := re.fullmatch(rf"escribir ({OPER})", s)):
            instr.append(("escribir", m.group(1), n)); continue
        if s in ("fin_linea", "retornar", "alto"):
            instr.append((s, n)); continue
        if (m := re.fullmatch(rf"llamar ({NOMBRE})", s)):
            instr.append(("llamar", m.group(1), n)); continue
        if (m := re.fullmatch(rf"arreglo ({NOMBRE}) (\d+) ({CONST})", s)):
            instr.append(("arreglo", m.group(1), int(m.group(2)), m.group(3), n)); continue
        if (m := re.fullmatch(rf"({NOMBRE})\[({OPER})\] = ({OPER})", s)):
            instr.append(("esc_idx", m.group(1), m.group(2), m.group(3), n)); continue
        if (m := re.fullmatch(rf"({NOMBRE}) = ({NOMBRE})\[({OPER})\]", s)):
            instr.append(("leer_idx", m.group(1), m.group(2), m.group(3), n)); continue
        if (m := re.fullmatch(rf"({NOMBRE}) = ({OPER}) ({'|'.join(map(re.escape, BINOPS))}) ({OPER})", s)):
            instr.append(("bin", m.group(1), m.group(2), m.group(3), m.group(4), n)); continue
        if (m := re.fullmatch(rf"({NOMBRE}) = ({'|'.join(map(re.escape, UNOPS))}) ({OPER})", s)):
            instr.append(("un", m.group(1), m.group(2), m.group(3), n)); continue
        if (m := re.fullmatch(rf"({NOMBRE}) = ({OPER})", s)):
            instr.append(("copia", m.group(1), m.group(2), n)); continue
        raise ErrorMVT(f"línea {n} del .tac: instrucción no válida: {s}")
    for ins in instr:
        destino = None
        if ins[0] == "ir":
            destino = ins[1]
        elif ins[0] in ("si", "si_falso"):
            destino = ins[2]
        if destino is not None and destino not in etiquetas:
            raise ErrorMVT(f"línea {ins[-1]} del .tac: la etiqueta {destino} no existe")
        if ins[0] == "llamar" and "proc " + ins[1] not in etiquetas:
            raise ErrorMVT(f"línea {ins[-1]} del .tac: el procedimiento {ins[1]} no existe")
    return instr, etiquetas


def binop(op, a, b, n):
    if op in ("==", "!="):
        return (a == b) if op == "==" else (a != b)
    if op == "+" and isinstance(a, str) and isinstance(b, str):
        return a + b
    num = (int, float)
    if isinstance(a, bool) or isinstance(b, bool) or not isinstance(a, num) or not isinstance(b, num):
        raise ErrorMVT(f"línea {n} del .tac: '{op}' con operandos no numéricos ({fmt(a)}, {fmt(b)})")
    if type(a) is not type(b):
        raise ErrorMVT(f"línea {n} del .tac: '{op}' mezcla entero y real sin a_real ({fmt(a)}, {fmt(b)})")
    if op == "+": return a + b
    if op == "-": return a - b
    if op == "*": return a * b
    if op in ("/", "%"):
        if b == 0:
            raise ErrorMVT("división para cero")
        if isinstance(a, int):
            q = abs(a) // abs(b) * (1 if (a >= 0) == (b >= 0) else -1)
            return q if op == "/" else a - b * q
        if op == "%":
            raise ErrorMVT(f"línea {n} del .tac: '%' con reales")
        return a / b
    if op == "<": return a < b
    if op == ">": return a > b
    if op == "<=": return a <= b
    if op == ">=": return a >= b


def ejecutar(instr, etiquetas, contar=False, limite=2_000_000):
    mem, arr, pila, linea, pc, pasos = {}, {}, [], [], 0, 0

    def val(s, n):
        if es_const(s):
            return constante(s)
        if s not in mem:
            raise ErrorMVT(f"línea {n} del .tac: {s} se usa sin valor")
        return mem[s]

    while pc < len(instr):
        ins = instr[pc]; pc += 1; pasos += 1; n = ins[-1]
        if pasos > limite:
            raise ErrorMVT("demasiadas instrucciones (¿un ciclo infinito?)")
        k = ins[0]
        if k == "copia":
            mem[ins[1]] = val(ins[2], n)
        elif k == "bin":
            mem[ins[1]] = binop(ins[3], val(ins[2], n), val(ins[4], n), n)
        elif k == "un":
            op, v = ins[2], val(ins[3], n)
            if op == "-":
                if isinstance(v, bool) or not isinstance(v, (int, float)):
                    raise ErrorMVT(f"línea {n} del .tac: '-' con {fmt(v)}")
                mem[ins[1]] = -v
            elif op == "!":
                if not isinstance(v, bool):
                    raise ErrorMVT(f"línea {n} del .tac: '!' con {fmt(v)}")
                mem[ins[1]] = not v
            elif op == "a_real":
                if isinstance(v, bool) or not isinstance(v, int):
                    raise ErrorMVT(f"línea {n} del .tac: a_real con {fmt(v)}")
                mem[ins[1]] = float(v)
            else:
                mem[ins[1]] = fmt(v)
        elif k == "ir":
            pc = etiquetas[ins[1]]
        elif k in ("si", "si_falso"):
            v = val(ins[1], n)
            if not isinstance(v, bool):
                raise ErrorMVT(f"línea {n} del .tac: la condición {fmt(v)} no es logica")
            if v == (k == "si"):
                pc = etiquetas[ins[2]]
        elif k == "escribir":
            linea.append(fmt(val(ins[1], n)))
        elif k == "fin_linea":
            print(" ".join(linea)); linea = []
        elif k == "arreglo":
            arr[ins[1]] = [constante(ins[3])] * ins[2]
        elif k in ("leer_idx", "esc_idx"):
            nombre = ins[2] if k == "leer_idx" else ins[1]
            if nombre not in arr:
                raise ErrorMVT(f"línea {n} del .tac: {nombre} no es un arreglo")
            i = val(ins[3] if k == "leer_idx" else ins[2], n)
            if isinstance(i, bool) or not isinstance(i, int):
                raise ErrorMVT(f"línea {n} del .tac: índice {fmt(i)} no entero")
            if not 0 <= i < len(arr[nombre]):
                raise ErrorMVT(f"índice fuera de rango: {nombre}[{i}]")
            if k == "leer_idx":
                mem[ins[1]] = arr[nombre][i]
            else:
                arr[nombre][i] = val(ins[3], n)
        elif k == "proc":
            raise ErrorMVT(f"línea {n} del .tac: se llegó a 'proc {ins[1]}' sin llamarlo (falta 'alto' al final del programa principal)")
        elif k == "llamar":
            pila.append(pc); pc = etiquetas["proc " + ins[1]] + 1
        elif k == "retornar":
            if not pila:
                raise ErrorMVT(f"línea {n} del .tac: retornar sin llamada")
            pc = pila.pop()
        elif k == "alto":
            break
    if linea:
        print(" ".join(linea))
    return pasos


def main():
    if len(sys.argv) < 2:
        print(__doc__); sys.exit(1)
    try:
        instr, et = cargar(open(sys.argv[1], encoding="utf-8").read())
        pasos = ejecutar(instr, et)
    except ErrorMVT as e:
        sys.stdout.flush()
        print(f"ERROR ejecución: {e}", file=sys.stderr); sys.exit(2)
    if "--contar" in sys.argv:
        print(f"# instrucciones: {len(instr)} · ejecutadas: {pasos}", file=sys.stderr)


if __name__ == "__main__":
    main()
