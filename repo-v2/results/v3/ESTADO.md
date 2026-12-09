# Estado de la investigación (v3) — nota para retomar

Fecha de la última actualización: 2026-12-04. Rama `v3-investigacion`, último commit de esta
nota: ver `git log`. Los commits no incluyen `graphify-out/`, que es derivado.

## 1. Qué está demostrado (en el paper, `paper/paper_en_v2.tex`)

- **Equivalencia** (Prop. 8.6): existe un bloque con puertos ⇔ existe un enchufe ⇔ la conjetura de
  Sheehan es falsa. Un enchufe con s_W = 0 es lo mismo que un gadget rígido con s_W = 0.
- **Un tramo** (Teor. 8.7): un par rígido con un único tramo induce un enchufe; por tanto
  Sheehan ⇔ no existen pares rígidos de ese tipo.
- **Corte de 2 aristas en el patrón {1,1}** (Def. 8.11, Prop. 8.12): casos (a)–(d). En (d), el
  número de ciclos buenos es hp(X)·hp(Y) − 1, y el par es rígido solo si ambos lados son enchufes de
  un tramo.
- **Teorema 8.15 (patrón {1,1})** (era el 8.13 antes del 2026-11-21): (a) no hay pares rígidos con n ≤ 15 (cómputo); (b) si Γ tiene un
  corte de 2 aristas, o Sheehan es falsa o n ≥ 32; (c) si Sheehan se cumple, un par rígido de orden
  ≤ 31 no tiene corte de 2 aristas.
- **Prop. 8.13 (`prop:rigidplug`)** (2026-11-21): todo par {1,1} rígido es él mismo un enchufe de un tramo
  (puertos u₂, w₂). Por tanto: existe par {1,1} rígido ⇔ existe enchufe de un tramo, con o sin
  corte, y m₀ ≤ n₀ ≤ 2m₀. El caso «sin corte» deja de ser un caso aparte.
- **Observación 8.14 (`rem:nogo`)**: el doblado no se extiende a dos tramos (argumento de Smith y
  búsqueda de redes).
- **Observación 8.16**: el patrón {1,1} para todo n sigue abierto; equivale a la existencia de
  enchufes de un tramo.

## 2. Evidencia computacional (no es demostración para todo n)

- Pares {1,1} sin rígidos hasta n = 15; mínimo exacto de ciclos buenos 3, 5, 7, 7, 7, 7, 7, 11 para
  n = 8..15 (`results/v3/exact11_n14_15.txt`, `results/v3/LEEME.md`).
- Sin corte de 2 aristas, mínimo de ciclos buenos 7, 7, 11, 15, 15, 15, 19 para n = 8..14
  (`results/v3/nocut11_n8_14.txt`), y para n = 15 **ningún par sin corte tiene menos de 24**
  (`results/v3/nocut11_n15_cap24.txt`). Es evidencia computacional, no una cota.
- Enchufes de un tramo (s = 1): ninguno con m ≤ 15 (`results/v3/plug1_m4_14.txt`,
  `results/v3/plug1_m15.txt`; m = 15 son 11 599 922 665 lados, hp mínimo 6). Por la Prop.
  `prop:rigidplug` esto prueba por separado que no hay pares {1,1} rígidos con n ≤ 15.
- Redes de copias de un par rígido más vértices extra (`src/c/v3/net11.c`): ninguna red de hasta
  7 elementos da unicidad a partir de lo que la rigidez controla (Obs. `rem:nogo` del paper, que
  todavía dice 6; el caso de 7 está en `CORTES-11.md` y `results/v3/net7_43.txt`, `net7_52.txt`).
- Enchufes con s_W = 0 (clases Z y B): ninguno con hp = 1 para m ≤ 15. Mínimos de caminos
  hamiltonianos 6, 8, 10, 12, 12, 12, 12, 16, 18, 24, 24, 24 para m = 5..15
  (`results/v3/plug_s0_classes_m5_13.txt`, `results/v3/plug_s0_classes_m15.txt`).
- Recocido simulado para n = 15..22: mínimo encontrado 11 (no es una cota)
  (`results/v3/anneal11_*.txt`).

## 3. Lo que queda abierto

- **Resuelto (2026-12-04), Lema 8.16 y Teorema 8.17 del paper (`lem:splice`, `thm:plugsheehan`):** un enchufe de un tramo de m vértices da, por el empalme de Brinkmann–De Pauw, un grafo 4-regular con un único ciclo hamiltoniano de 127 + 55m vértices. Por tanto Sheehan ⇒ no hay pares {1,1} rígidos para ningún n (Teorema 8.19(b)). Ver `CORTES-11.md` (última sección) y `results/v3/bdp_seed_check.txt`. La numeración de §1 es anterior: la Obs. `rem:nogo` es ahora la 8.18 y el teorema del patrón {1,1} el 8.19, cuyas partes (b), (c) antiguas (n ≥ 32) se han sustituido. Además, Corolario 8.18 (`cor:pattern1k`): Sheehan excluye también los patrones {1,k}, k ≥ 2, en particular {1,2} y {1,3}; con él la Obs. `rem:nogo` es la 8.19 y el teorema de {1,1} el 8.20. Siguen abiertos: excluir {1,1} sin Sheehan, el recíproco (¿un contraejemplo a Sheehan da un enchufe de un tramo?) y los patrones {2,2}, {1,1,1}, {1,1,2}, {1,1,1,1}.

- **Sheehan** para d = 4 (el caso 4-regular). Es equivalente a los resultados de §1; por la
  literatura (Haxell–Seamone–Verstraëte, Thomassen, Brinkmann–De Pauw), los métodos conocidos no
  llegan a d = 4 (ver `CORTES-11.md` y la conversación original).
- **{1,1} para todo n**: equivale a que no existan enchufes de un tramo (ver `CORTES-11.md`,
  actualización). Falta decidir si un enchufe de un tramo da un contraejemplo a Sheehan.
- **Plugs con s_W = 0 para todo m**: sin cota universal; la comprobación llega hasta m = 15.
- **Hipótesis refutada**: «todo Q con hp ≥ 2 tiene un camino que difiere de P por un circuito
  alternante de 4 aristas» es falsa (contraejemplos con m = 8, mínimo 6).

## 4. Cómo reproducir

- Paper: `cd repo-v2/paper && tectonic paper_en_v2.tex` (PDF de 34 páginas).
- Plugs con s_W = 0: `cc -O2 -o wcls src/c/v3/wcls.c && CAP=40 ./wcls 13`
  (m = 15 se reparte con `SPLIT=i/8`).
- Estructura de extremales: `python3 src/python/v3/wcls_struct.py <salida.txt>`.
- {1,1} exhaustivo: `M=2 CAP=12 HIST=1 ./near111 14` (ver `results/v3/LEEME.md`).
- Verificaciones independientes: `src/python/v3/verifica_anneal.py`, `test_plug1.py`, `test_cut2.py`.

## 5. Archivos clave

- `paper/paper_en_v2.tex`, `paper/paper_en_v2.pdf`: el paper.
- `CAMBIOS-v3.md`: changelog de la versión 3.
- `CORTES-11.md`: notas del análisis de cortes de 2 aristas.
- `results/v3/LEEME.md`: resultados por sección.
- `src/c/v3/`: `near111.c`, `plug1.c`, `wcls.c`, `quot11.c`, `anneal11.c`.
- `src/python/v3/`: verificaciones y análisis.
