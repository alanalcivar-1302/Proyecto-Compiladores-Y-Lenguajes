# Plan del equipo · Proyecto final MiniLang · E1

Compiladores y Lenguajes (ICCD422) · GR2CC · 2026-B · Grupo 3

## 1. Integrantes

| N.º | Integrante | Usuario de GitHub |
|---|---|---|
| 1 | Silva Espín Byron Andrés | Byron-Silva |
| 2 | Alcivar, Alan | alanalcivar-1302 |
| 3 | Escobar, Michael | LeandroEscobar12 |
| 4 | Ponce, Gabriel | <usuario> |

## 2. Responsable de cada archivo

| Archivo | Fase | Responsable principal | Apoyo |
|---|---|---|---|
| `minilang.l` | Analizador léxico (Flex) | Byron Silva | Alan Alcivar |
| `minilang.y` | Analizador sintáctico (Bison) | Alan Alcivar | Byron Silva |
| `tabla.c` | Tabla de símbolos y ámbitos | Michael Escobar | Gabriel Ponce |
| `generador.c` | Análisis semántico y código de tres direcciones | Gabriel Ponce | Michael Escobar |
| `optimizador.c` | Optimización del código | Gabriel Ponce | Alan Alcivar |

## 3. Extensión del grupo

- Extensión: **G3 – Selección múltiple (`segun` / `caso` / `otro`)**
- Coordina la extensión: **Byron Silva**

## 4. Forma de trabajo

- Repositorio privado con el kit sin cambios como primer commit; después, un commit por cada avance que funcione.
- Cada integrante hace sus commits con su propio usuario.
- Antes de entregar: `make -C src limpiar && make -C src` y `./src/mlc -p pruebas/3_errores/01_lexico.ml`.

- Michael Escobar (usuario GitHub: LeandroEscobar12)
- Gabriel Ponce (usuario GitHub: gabrielponce02)
