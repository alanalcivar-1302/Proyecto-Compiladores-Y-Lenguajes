#!/usr/bin/env python3
"""probar.py · Pruebas automáticas del proyecto final (compilador de MiniLang).

Uso:  python3 probar.py avance1            análisis léxico y sintáctico (Semana 12)
      python3 probar.py avance2            semántica y código de tres direcciones (Semana 14)
      python3 probar.py final N            todo, más la optimización y la extensión del grupo N (Semana 16)
      python3 probar.py final N -v         además muestra las diferencias

Se ejecuta desde la carpeta del kit, después de compilar con  make -C src.
Qué se compara:
  - programas correctos: lo que imprime  python3 mvt.py programa.tac  (archivo .salida);
  - programas con errores: el conjunto de pares (clase, línea) de los mensajes  ERROR <clase> línea <n>:  (archivo .errores);
  - optimización: la salida con -O debe ser la misma y las instrucciones ejecutadas deben bajar al menos
    el porcentaje del archivo .reduccion, respecto de su propio código sin -O.
"""
import glob
import os
import re
import subprocess
import sys

AQUI = os.path.dirname(os.path.abspath(__file__))
MLC = os.path.join(AQUI, "src", "mlc")
MVT = os.path.join(AQUI, "mvt.py")
TAC = os.path.join(AQUI, ".prueba.tac")
VERBOSO = "-v" in sys.argv


def leer(p):
    return open(p, encoding="utf-8").read()


def compilar(ml, *op):
    try:
        return subprocess.run([MLC, ml, "-o", TAC, *op], capture_output=True, text=True, timeout=20)
    except subprocess.TimeoutExpired:
        return None


def ejecutar():
    try:
        r = subprocess.run([sys.executable, MVT, TAC, "--contar"], capture_output=True, text=True, timeout=60)
    except subprocess.TimeoutExpired:
        return None, None, "la máquina virtual tardó demasiado"
    m = re.search(r"ejecutadas: (\d+)", r.stderr)
    return r.stdout, int(m.group(1)) if m else None, r.stderr.strip()


def errores(texto):
    return {(c, int(n)) for c, n in re.findall(r"ERROR (\S+) línea (\d+):", texto)}


def esperados(p):
    return {(l.split()[0], int(l.split()[1])) for l in leer(p).splitlines() if l.strip()}


def fmt_err(s):
    return ", ".join(f"{c} {n}" for c, n in sorted(s, key=lambda x: (x[1], x[0]))) or "ninguno"


def probar(ml, modo):
    """Devuelve (bien, detalle)."""
    base = ml[:-3]
    if modo == "sintaxis":                                     # avance 1: solo -p
        r = compilar(ml, "-p")
        if r is None:
            return False, "el compilador no terminó"
        if os.path.exists(base + ".errores"):
            exp = {e for e in esperados(base + ".errores") if e[0] != "semántico"}
            obt = errores(r.stderr)
            return (r.returncode != 0 and obt == exp), f"esperado: {fmt_err(exp)} · obtenido: {fmt_err(obt)}"
        return r.returncode == 0, r.stderr.strip()[:300]
    r = compilar(ml)
    if r is None:
        return False, "el compilador no terminó"
    if os.path.exists(base + ".errores"):
        exp, obt = esperados(base + ".errores"), errores(r.stderr)
        return (r.returncode != 0 and obt == exp), f"esperado: {fmt_err(exp)} · obtenido: {fmt_err(obt)}"
    if r.returncode != 0:
        return False, "no compiló: " + r.stderr.strip()[:300]
    sal, n, err = ejecutar()
    exp = leer(base + ".salida")
    if sal != exp:
        return False, f"salida esperada:\n{exp}salida obtenida:\n{sal}{err}"
    if modo == "optimizacion":
        r2 = compilar(ml, "-O")
        if r2 is None or r2.returncode != 0:
            return False, "no compiló con -O"
        sal2, n2, err2 = ejecutar()
        if sal2 != exp:
            return False, f"con -O la salida cambió:\n{sal2}{err2}"
        req = int(leer(base + ".reduccion"))
        red = 100 * (1 - n2 / n)
        return red >= req, f"instrucciones ejecutadas: {n} sin -O, {n2} con -O ({red:.0f} % menos; se exige {req} %)"
    return True, ""


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ("avance1", "avance2", "final"):
        print(__doc__); sys.exit(1)
    if not os.path.exists(MLC):
        print("No existe src/mlc: compilen primero con  make -C src"); sys.exit(1)
    etapa = sys.argv[1]
    P = os.path.join(AQUI, "pruebas")
    grupos = []
    if etapa == "avance1":
        grupos = [("Sintaxis: programas correctos", "1_sintaxis", "sintaxis", None),
                  ("Sintaxis: programas de ejecución", "2_ejecucion", "sintaxis", None),
                  ("Errores léxicos y sintácticos", "3_errores", "sintaxis", r"0[1-5]_")]
    else:
        grupos = [("Ejecución básica", "1_sintaxis", "ejecucion", None), ("Ejecución", "2_ejecucion", "ejecucion", None),
                  ("Errores", "3_errores", "ejecucion", None if etapa == "final" else r"(0[6-9]|10)_")]
    if etapa == "final":
        if len(sys.argv) < 3 or sys.argv[2] not in "1234":
            print("Uso: python3 probar.py final N   (N = número de grupo)"); sys.exit(1)
        grupos += [("Optimización", "4_optimizacion", "optimizacion", None),
                   (f"Extensión del grupo {sys.argv[2]}", f"grupo{sys.argv[2]}", "ejecucion", None)]
    total = bien = 0
    por_seccion = {}
    for titulo, carpeta, modo, filtro in grupos:
        print(f"\n== {titulo} ({carpeta})")
        for ml in sorted(glob.glob(os.path.join(P, carpeta, "*.ml"))):
            if filtro and not re.match(filtro, os.path.basename(ml)):
                continue
            ok, det = probar(ml, modo)
            total += 1; bien += ok
            s = por_seccion.setdefault(titulo, [0, 0]); s[0] += ok; s[1] += 1
            print(f"  {'bien' if ok else 'MAL '}  {os.path.basename(ml)}")
            if det and (VERBOSO or not ok):
                print("        " + det.replace("\n", "\n        ").rstrip())
    if os.path.exists(TAC):
        os.remove(TAC)
    print("\nResumen:")
    for t, (b, n) in por_seccion.items():
        print(f"  {t}: {b} de {n}")
    print(f"Total {etapa}: {bien} de {total} pruebas correctas.")


if __name__ == "__main__":
    main()
