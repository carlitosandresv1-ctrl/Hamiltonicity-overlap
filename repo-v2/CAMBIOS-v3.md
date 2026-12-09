# Cambios de la versión 3 del artículo (sobre `paper/paper_en_v2.tex`)

El PDF `paper/paper_en_v2.pdf` está recompilado con el texto actual (4 dic 2026). Últimos cambios: la Observación `rem:nogo` cubre ahora las redes de hasta 7 piezas (antes 6); y §8.3 incluye la Definición `def:diamond` y la Proposición `prop:diamond` (expansión en rombo), con la tabla de μ(m) y ν(m) para m = 4..15. Ver `CORTES-11.md`.

## Resultados nuevos

- **Proposición «Port blocks, plugs and Sheehan's conjecture»** (§8.2, tras el Lema 8.5). Son equivalentes: existe un bloque con puertos (Def. 7.x), existe un enchufe (Def. 8.4) y la conjetura de Sheehan es falsa. Los enchufes son lo mismo que los gadgets rígidos con s_W = 0. Comprobado en `src/python/v3/test_cut2.py`: 400 bloques candidatos y 200 desdoblamientos de vértice.
- **Patrón {1,1,1}.** Existe un gadget con o_W = s_W = 3 desde m = 7: triángulo (0,1,6) más cuadrilátero (2,3,5,4), con dos caminos hamiltonianos. La Prop. 8.3 solo usa o_W, así que excluir los pares rígidos {1,1,1} también es tan difícil como Sheehan. Datos en `results/v3/gadgets111.txt`; inserciones comprobadas en `src/python/v3/test_gadget111.py` (300).

- **Recorrido exhaustivo de {1,1} hasta n = 15** (párrafo tras el Lema 8.9). Antes llegaba a n ≤ 14. En n = 15 hay 3 098 734 688 pares, ninguno rígido, y el mínimo de ciclos buenos pasa de 7 a 11. Para n = 13..15 ningún par tiene 8, 9 o 10 ciclos buenos. En los pares mínimos recontados, H* no está en Γ. Se añade, presentado como indicio y no como cota, que el recocido no encuentra menos de 11 para n = 16..22. Datos en `results/v3/exact11_n14_15.txt` y `results/v3/anneal11_*.txt`.

- **Definición «One-stretch plug» y Proposición «Two-edge cuts in the pattern {1,1}»** (`def:plug1`, `prop:cut11`, tras el párrafo del recorrido de {1,1}). Sea un corte de 2 aristas de Γ:
  - (a) Una sola arista del corte en S es imposible.
  - (b) Si las dos están en S, un par rígido da un bloque con puertos.
  - (c) Si un lado no tiene tramos, un par rígido da un enchufe.
  - (d) Si hay un tramo a cada lado, todo ciclo distinto de H es bueno y hay exactamente hp(X)·hp(Y) − 1 ciclos buenos.

  Suponiendo Sheehan, un par rígido {1,1} con corte existe si y solo si existe un enchufe de un tramo. No hay ninguno con ≤ 14 vértices (`plug1.c`), así que hace falta n ≥ 30. Se añade el párrafo que lo relaciona con los mínimos (3, 5, 7, 7, 7, 7, 7, 11, … y el salto de hp_min de 4 a 6 en m = 11) y con el mínimo sin cortes (7, 7, 11, 15, 15, 15, 19). Se amplía el problema abierto 4. Notas de trabajo en `CORTES-11.md`.

- **Teorema 8.13 (el patrón {1,1}).** Para un par rígido con patrón {1,1}: (a) no existe con n ≤ 15 (cómputo exhaustivo); (b) si Γ tiene un corte de 2 aristas, o Sheehan es falsa o n ≥ 30 (usa la Prop. 8.12 y que no hay enchufes de un tramo con ≤ 14 vértices); (c) si Sheehan se cumple, un par rígido de orden ≤ 29 no tiene corte de 2 aristas. Observación 8.14: el caso {1,1} para todo n sigue abierto.

## Correcciones

- **Def. 8.1.** Se aclara que o_W = s_W equivale a que todo camino contenga P_W ∖ F_W. Ser rígido es una condición suficiente, no necesaria.
- **Final de §8.1, párrafo tras la Prop. 8.3 y problemas abiertos 1 y 4.** {1,1,1} deja de ser un patrón sin gadget. {1,1} es el único patrón de la ventana para el que no se sabe si es tan difícil como Sheehan (no hay gadget con o_W = s_W con m ≤ 14).
- **§8.1, gadgets rígidos con s_W = 0.** La búsqueda negativa se reinterpreta como Sheehan para órdenes pequeños.
- **§7.4 y problema abierto 2.** Encontrar un bloque con puertos refutaría Sheehan, así que la sustitución por bloques no puede cerrar el hueco del Cor. 7.x de ningún tamaño. El problema abierto 2 pasa a preguntar si (H₄) es estrictamente más fuerte que Sheehan.
- **Escalera de pesos.** Para el peso 4 (s = 2) la cota pasa de «a lo sumo 3» a «a lo sumo 2» ciclos (Lema 8.9 y Teor. 8.6).

## 2026-11-21

- **Numeración.** Las dos piezas nuevas se insertan antes del teorema del patrón {1,1}, que pasa de ser el Teorema 8.13 al **Teorema 8.15**; su observación pasa de 8.14 a 8.16. Las entradas anteriores de este archivo usan la numeración antigua.
- **Prop. 8.13, `prop:rigidplug` (nueva).** Todo par {1,1} rígido es él mismo un enchufe de un tramo, con puertos u₂, w₂. Por tanto existe un par {1,1} rígido si y solo si existe un enchufe de un tramo, con o sin corte de 2 aristas, y m₀ ≤ n₀ ≤ 2m₀. Se reescriben la observación tras el teorema del patrón {1,1} y el problema abierto 4.
- **Obs. 8.14, `rem:nogo` (nueva).** El doblado no se extiende a dos tramos: sustituyendo cada copia por un cuadrilátero se obtiene un grafo cúbico, y por el teorema de Smith la unicidad nunca se sigue de los cuatro recorridos que la rigidez controla. Búsqueda de redes con vértices extra hasta 6 piezas: ninguna (`src/c/v3/net11.c`).
- **Enchufes de un tramo, m = 15.** Ninguno entre 11 599 922 665 lados; hp mínimo 6 (`results/v3/plug1_m15.txt`). El Teorema 8.15 (antes 8.13) pasa de n ≥ 30 a n ≥ 32 en (b) y de n ≤ 29 a n ≤ 31 en (c).
- **Mínimo sin corte en n = 15.** Se añade al paper que ningún par sin corte de 2 aristas tiene menos de 24 ciclos buenos.

## 2026-12-04 (segunda parte): un enchufe de un tramo refuta Sheehan

- **Lema 8.16, `lem:splice` (nuevo).** Lema de empalme de Brinkmann–De Pauw (su Lema 3.1), con demostración.
- **Teorema 8.17, `thm:plugsheehan` (nuevo).** Un enchufe de un tramo de m vértices da un grafo 4-regular simple con un único ciclo hamiltoniano de 127 + 55m vértices. Por tanto Sheehan ⇒ no hay enchufes de un tramo ni pares {1,1} rígidos para ningún n. Comprobaciones en `src/python/v3/bdp/` y `results/v3/bdp_seed_check.txt`.
- **Numeración.** La Obs. `rem:nogo` pasa de 8.16 a 8.18 y el teorema del patrón {1,1} a 8.19; su observación a 8.20.
- **Teorema 8.19 (patrón {1,1}).** Las partes (b) y (c) (corte de 2 aristas, n ≥ 32) se sustituyen por: (b) si Sheehan se cumple, no hay ningún par rígido con patrón {1,1}.
- **Obs. 8.18 y 8.20, problema abierto 4 y resumen.** Actualizados: {1,1} queda resuelto bajo Sheehan; siguen abiertos el recíproco, la exclusión sin Sheehan y los demás patrones con dos o más tramos.
- **Intento negativo.** Modificaciones locales de un lado (`src/c/v3/inner1.c`, `results/v3/inner1_m6_12.txt`): ninguna se expresa con lo que la hipótesis controla. Está solo en `CORTES-11.md`.
- El PDF tiene 33 páginas.

## 2026-12-04 (tercera parte): patrones {1,k}

- **Corolario 8.18, `cor:pattern1k` (nuevo).** Un par rígido con patrón {1,k}, k ≥ 2, da un enchufe de un tramo al quitar el tramo largo; por el Teorema 8.17, Sheehan excluye {1,2} y {1,3}. Comprobación en `src/python/v3/test_1k.py`.
- **Numeración.** La Obs. `rem:nogo` pasa a 8.19, el teorema del patrón {1,1} a 8.20 y su observación a 8.21.
- **Problema abierto 4 y resumen.** Quedan los patrones {2,2}, {1,1,1}, {1,1,2} y {1,1,1,1}.
- El PDF tiene 34 páginas.

## 2026-12-09: auditoría, Corolario 8.22 y formalización en Lean

- **Corolario 8.22, `cor:ov3equiv` (nuevo).** (a) Sheehan ⇔ ov(n) ≥ 3 para todo n. (b) ov(n) ≥ 4 para todo n ≥ 4 ⇔ no existe ningún par rígido con patrón {1,1,1}. Se sigue de los Teoremas 8.7 y 8.20(b), del Corolario 8.18 y del gadget {1,1,1} de 7 vértices.
- **Restricción n ≥ 9.** La Proposición 7.4 (motor de iteración) se enuncia orden a orden; (H₄) en el Corolario 7.14 y la hipótesis de la Proposición 8.3 se limitan a pares con al menos nueve vértices. Sin esa restricción los pares rígidos de n = 6, 7, 8 las refutaban. El Corolario 7.14 tiene ahora demostración.
- **Escalera de pesos.** El peso 4 pasa de «abierto» a «vacío si Sheehan»; quedan dos peldaños (6 y 8), y el primero es exactamente el patrón {1,1,1}.
- **Resumen, introducción y apertura de §8** actualizados con la equivalencia ov(n) ≥ 3.
- **Bibliografía.** Se añade el preprint de Liu, Liu y Ning (arXiv:2611.06985), que baja el umbral de grado de 23 a 17.
- **Lean.** `lean/Overlap.lean` (Lean 4, sin dependencias): Teorema 6.1, identidad de la escalera y caso s = 0 demostrados; Corolarios 8.8 y 8.22 deducidos de los teoremas anteriores tomados como hipótesis. La formalización detectó que (b) necesita n ≥ 4, porque ov(3) = 3.
- El PDF tiene 35 páginas; fecha «December 2026».
