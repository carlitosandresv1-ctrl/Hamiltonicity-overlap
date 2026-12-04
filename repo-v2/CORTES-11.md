# Pares {1,1} con un corte de 2 aristas

Nota de trabajo (v3). No está en el paper. Notación del paper:
- (F, H) es un par, Γ = F ∪ H y S = F ∩ H = {u₁w₁, u₂w₂}, dos tramos unitarios disjuntos.
- H = u₁w₁ A u₂w₂ B u₁.
- Los vértices u_i, w_i tienen grado 3 en Γ y todos los demás grado 4.
- Un ciclo hamiltoniano de Γ es **bueno** si renuncia a alguna arista no compartida de H. Por el Cor. 7.9 (`cor:reform`), el par es rígido si y solo si Γ no tiene ciclos buenos.
- Para un lado X de un corte, hp(X) es el número de caminos hamiltonianos de Γ[X] entre sus dos puertos.

## Resultado

**Teorema.** Sea (F, H) un par {1,1} cuyo Γ tiene un corte de 2 aristas {e, f}. Entonces e, f ∈ H, y los lados X e Y del corte son los conjuntos de vértices de los dos arcos de H − {e, f}. Además:

- (a) No puede pasar que exactamente una de e, f esté en S.
- (b) Si e, f ∈ S y el par es rígido, el lado X = A es un bloque con puertos (Def. `def:gadget`), y la conjetura de Sheehan es falsa.
- (c) Si e, f ∉ S, uno de los lados no contiene ningún tramo y el par es rígido, ese lado es un enchufe (Def. `def:plug`), y la conjetura de Sheehan es falsa.
- (d) Si e, f ∉ S y cada lado contiene un tramo, entonces **todo ciclo hamiltoniano distinto de H es bueno**, y Γ tiene exactamente hp(X)·hp(Y) − 1 ciclos buenos. En particular, el par es rígido si y solo si hp(X) = hp(Y) = 1.

**Corolario.** Si la conjetura de Sheehan es cierta, un par {1,1} rígido con un corte de 2 aristas está en el caso (d) y sus dos lados son *enchufes de un tramo*. Recíprocamente, sin suponer nada, dos enchufes de un tramo pegados por un corte de 2 aristas forman un par {1,1} rígido. Por tanto, suponiendo Sheehan:

> existe un par {1,1} rígido con un corte de 2 aristas ⇔ existe un enchufe de un tramo.

**Definición (enchufe de un tramo).** Es un grafo simple X con estas propiedades:
- tiene un camino hamiltoniano P de x a y y una arista s = ab de P;
- (E(X) ∖ E(P)) ∪ {s} es un 2-factor de X;
- P es el **único** camino hamiltoniano de X de x a y.

Entonces x, y, a y b tienen grado 3, o grado 2 cuando x o y es un extremo de s, y los demás vértices tienen grado 4. Son exactamente los lados del caso (d) con hp = 1.

## Demostración

**Lema 1 (el corte).** H es un ciclo que pasa por los dos lados, así que cruza el corte un número par de veces, al menos 2, y solo puede hacerlo por e y por f. Por tanto e, f ∈ H, y X e Y son los dos arcos de H − {e, f}. Lo mismo vale para cualquier ciclo hamiltoniano C: contiene e y f, y recorre X por un camino hamiltoniano de Γ[X] entre los extremos x (de e) e y (de f) que están en X. Recíprocamente, dos caminos así, uno en X y otro en Y, junto con e y f, forman un ciclo hamiltoniano. Así que #HC(Γ) = hp(X)·hp(Y). Además x ≠ y: si fueran iguales, X = {x}, y x tendría grado ≤ 2. Las aristas de F que no son e ni f no cruzan el corte. Escribimos P_X = H ∩ Γ[X], que es un camino hamiltoniano de x a y.

**Lema 2 (un lado con a lo sumo una arista de S).** Supongamos que P_X contiene a lo sumo una arista de S, y sea Q ≠ P_X otro camino hamiltoniano de Γ[X] de x a y. Entonces el ciclo C = Q ∪ P_Y ∪ {e, f} es bueno.

*Demostración.* C es un ciclo hamiltoniano distinto de H, y H ∖ C = P_X ∖ Q. Como |Q| = |P_X| y Q ≠ P_X, ese conjunto no es vacío. Si C no fuera bueno, H ∖ C ⊆ S, y entonces P_X ∖ Q = {s} para la única arista s = ab de S en P_X. En ese caso Q contiene P_X − s, que son dos caminos: uno de x a a y otro de b a y (o con a y b intercambiados). Esos dos caminos cubren X, y la única arista de Γ que los une en un camino de x a y es ab = s, porque Γ es simple. Eso contradice s ∉ Q. ∎

En particular, si el par es rígido y P_X contiene a lo sumo una arista de S, entonces hp(X) = 1.

**(a)** Si e = u₁w₁ ∈ S y f ∉ S, entonces u₁ está en X y w₁ en Y, y u₂, w₂ están en el mismo lado. La suma de los grados en Γ de los vértices de X es 4|X| − 1 − (0 o 2), que es impar. Pero también vale 2|E(Γ[X])| + 2, que es par. Contradicción. Este caso no usa la rigidez.

**(b)** e = u₁w₁ y f = u₂w₂, de modo que X = {w₁, …, u₂} (el arco A) no contiene ninguna arista de S. Por el Lema 2, hp(X) = 1. En Γ[X], w₁ y u₂ tienen grado 2 y los demás grado 4. Γ[X] es conexo, porque tiene un camino hamiltoniano. Es por tanto un bloque con puertos, y por la Prop. `prop:portplug` Sheehan es falsa.

**(c)** Si X no contiene ningún tramo, todos sus vértices tienen grado 4 en Γ. En Γ[X], los puertos x ≠ y tienen grado 3 y los demás grado 4, y Γ[X] es simple. Por el Lema 2, hp(X) = 1, así que Γ[X] es un enchufe y Sheehan es falsa (Lema `lem:doubling`).

**(d)** Cada lado contiene exactamente una arista de S. Sea C ≠ H un ciclo hamiltoniano. Por el Lema 1, C = Q_X ∪ Q_Y ∪ {e, f}, con Q_X ≠ P_X o Q_Y ≠ P_Y; digamos Q_X ≠ P_X. Si C no fuera bueno, P_X ∖ Q_X ⊆ S, y el argumento del Lema 2 da una contradicción. Por tanto todo ciclo hamiltoniano distinto de H es bueno (en particular H* no está en Γ), y el número de ciclos buenos es hp(X)·hp(Y) − 1. ∎

*Pegado.* Si X e Y son enchufes de un tramo, se unen el puerto y_X con x_Y y el puerto y_Y con x_X por aristas nuevas, que se añaden a H. Sale un par {1,1}:
- H es P_X, la arista y_X x_Y, P_Y y la arista y_Y x_X;
- F es la unión de los 2-factores de X y de Y;
- F ∩ H es el conjunto de los dos tramos, que son unitarios y están en lados distintos;
- su único ciclo hamiltoniano es H, por el Lema 1.

## Comprobación por ordenador

Programa `src/c/v3/plug1.c`. Para cada tamaño m enumera todos los lados posibles del caso (d): P = 0…m−1, tramo en jj+1 con j ≤ (m−2)/2 (el resto sale por reflexión), y todos los 2-factores F_X con F_X ∩ P = {jj+1}. Para cada uno cuenta hp. Resultados en `results/v3/plug1_m4_14.txt`.

| m | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| lados | 1 | 1 | 11 | 59 | 533 | 3 969 | 42 617 | 404 132 | 5 115 578 | 58 790 997 | 859 523 728 | 11 599 922 665 |
| hp mínimo | 2 | 3 | 4 | 4 | 4 | 4 | 4 | 6 | 6 | 6 | 6 | 6 |
| enchufes de un tramo (hp = 1) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

La columna m = 15 es del 2026-11-21 (`results/v3/plug1_m15.txt`, 7 ejecuciones, una por posición del tramo).

Una primera versión de `plug1.c` generaba algunos 2-factores varias veces. Eso infló el recuento de lados, pero no el mínimo de hp ni la ausencia de enchufes, porque todos los lados se visitaban. Está corregido, y el recuento corregido coincide con una enumeración por fuerza bruta en Python para m = 6..8.

Hay valores de hp impares (3, 5, 7, 9, 11…), así que no hay ninguna obstrucción de paridad.

Comprobaciones independientes (`src/python/v3/test_plug1.py`):
- Una enumeración en Python, comprobada contra fuerza bruta sobre todos los conjuntos de cuerdas, reproduce los histogramas de m = 6, 7, 8.
- 300 pares obtenidos pegando dos lados al azar son pares {1,1} válidos y tienen exactamente hp(X)·hp(Y) ciclos hamiltonianos.

**Consecuencia numérica.** Por (d), el mínimo de ciclos buenos entre los pares {1,1} de n vértices con un corte que separa los tramos es

  min { hp_min(a)·hp_min(b) : a + b = n, a, b ≥ 4 } − 1,

que vale 3, 5, 7, 7, 7, 7, 7, 11, 11, 11, 11 para n = 8..18. Coincide con los mínimos exactos de `nocut11_n8_14.txt` (pares con corte) y de `exact11_n14_15.txt` (n = 15). El salto de 7 a 11 en n = 15 es el salto de hp_min de 4 a 6 en m = 11. Los bloques que aparecían en `bloques11.txt` son los lados de mínimo hp: el K₄ (m = 4, hp = 2), el de 5 vértices (hp = 3) y los de 6 y 7 (hp = 4).

**Consecuencia para los pares rígidos.** Suponiendo Sheehan, un par {1,1} rígido con un corte de 2 aristas necesita dos enchufes de un tramo, y por la tabla cada uno tiene m ≥ 16. Así que tendría n ≥ 32.

## Lo que queda abierto

- **Existencia de enchufes de un tramo.** No se sabe si su existencia equivale a refutar Sheehan. Pegar un enchufe de un tramo consigo mismo da un par {1,1} rígido con un único ciclo hamiltoniano, pero con cuatro vértices de grado 3, no 4-regular. Contraer el tramo da un grafo con solo dos vértices de grado 3, pero puede crear caminos «incompatibles», que es el mismo obstáculo de la Observación `rem:ports`.
- **Pares sin cortes de 2 aristas.** Ahí el mínimo de ciclos buenos crece: 7, 7, 11, 15, 15, 15, 19 para n = 8..14 (`nocut11_n8_14.txt`). Es solo una tendencia.

## Actualización (2026-11-21): el caso sin corte no es un caso aparte

**Proposición (`prop:rigidplug` en el paper).** Si (F, H) es un par {1,1} rígido de n vértices, entonces Γ mismo, con puertos x = u₂, y = w₂, camino P = H − u₂w₂ y tramo s = u₁w₁, es un enchufe de un tramo de n vértices con los puertos adyacentes. No se supone ni corte ni Sheehan.

*Demostración.* (E(Γ) ∖ E(P)) ∪ {s} = F es un 2-factor. Un camino hamiltoniano Q entre u₂ y w₂ no usa la arista u₂w₂, así que Q + u₂w₂ es un ciclo hamiltoniano que contiene u₂w₂, y por el Lema `lem:oneone` es H. Luego Q = P. ∎

**Consecuencia.** Existe un par {1,1} rígido ⇔ existe un enchufe de un tramo ⇔ existe un par {1,1} rígido con corte de 2 aristas (pegando dos copias). Si m₀ y n₀ son los órdenes mínimos, m₀ ≤ n₀ ≤ 2m₀. La enumeración de `plug1.c` (que admite la cuerda 0–(m−1)) es por sí sola una prueba independiente de que no hay pares {1,1} rígidos con n ≤ 15.

**Por qué esto no cierra el problema (el regreso).** Sea X un enchufe de un tramo con tramo ab, y D un dispositivo de dos puertos (grado 3 en los puertos, 4 en el resto) pegado a a y b por un corte de 2 aristas. Entonces hp(X + D) = hp(D): D se recorre por un único camino, y X queda cubierto por dos caminos x…a, b…y, que con ab dan un camino hamiltoniano con s, es decir P; la otra cobertura x…b, a…y no existe. Así que X + D es un enchufe (y Sheehan es falsa) solo si D ya lo era. Tomar D = X da otro enchufe de un tramo del doble de tamaño, sin fin. Cerrar la cadena en anillo crea cortes de 4 aristas y aparecen recorridos que la rigidez no controla: coberturas {u₁…w₁, u₂…w₂} y caminos hamiltonianos entre puertos cruzados; un anillo de k copias tiene al menos k ciclos hamiltonianos. Lo que la rigidez sí controla: caminos u_i…w_i (únicos), la cobertura {u₁…w₂, w₁…u₂} (única) y la cobertura {u₁…u₂, w₁…w₂} (no existe).

## Intento (2026-11-21): ¿un enchufe de un tramo refuta Sheehan? No se ha conseguido

Sea T = Γ un par {1,1} rígido con un único ciclo hamiltoniano, visto como pieza con cuatro polos u₁, w₁, u₂, w₂ (grado 3; les falta una arista). Un ciclo hamiltoniano de un grafo mayor recorre T en un **estado**: un camino hamiltoniano de T entre dos polos, o una cobertura de T por dos caminos con los cuatro polos como extremos.

**Lo que la rigidez controla (el «perfil»).**
- a = camino u₁…w₁: exactamente 1. b = camino u₂…w₂: exactamente 1.
- Y = cobertura {u₁…w₂, w₁…u₂}: exactamente 1 (con S da un ciclo hamiltoniano que contiene S, o sea H).
- Z = cobertura {u₁…u₂, w₁…w₂}: 0 (con S daría H, pero H − S no tiene esa forma).

**Lo que no controla.** X = cobertura {u₁…w₁, u₂…w₂}, y los cuatro caminos cruzados u₁…u₂, u₁…w₂, w₁…u₂, w₁…w₂.

**Proposición (no hay construcción «tipo doblado»).** Sea N un grafo 4-regular formado por k copias de T y un emparejamiento perfecto de los 4k polos. El número de ciclos hamiltonianos de N no puede valer 1 como consecuencia del perfil solo.

*Demostración.* El 4-ciclo C₄ = u₁w₁u₂w₂ tiene el mismo perfil: a = b = Y = 1, Z = 0 (y además X = 1 y dos caminos cruzados). Si se sustituye cada copia por C₄, N se convierte en un multigrafo cúbico N₀, y el número de ciclos hamiltonianos de N₀ es el mismo polinomio en los estados, evaluado en los valores de C₄. Por el teorema de Smith, cada arista de un multigrafo cúbico está en un número par de ciclos hamiltonianos, así que N₀ no tiene exactamente uno. ∎

Lo mismo vale si N deja dos polos libres (para construir un enchufe): se añade la arista entre ellos y se aplica Smith a esa arista. Con **un** vértice extra v de grado 4 el argumento sigue valiendo por el lema de la piruleta de Thomason: empezando en v, todos los demás vértices tienen grado impar, así que cada arista de v está en un número par de ciclos hamiltonianos. Con más vértices extra no hay argumento, y se buscó por ordenador.

**Búsqueda (`src/c/v3/net11.c`).** Redes de k copias de T y l vértices extra de grado 4, unidos por un emparejamiento perfecto de las 4(k+l) semiaristas (grafo simple). Se pide exactamente un ciclo hamiltoniano con todos los estados en {a, b, Y} y ninguno que use un estado no controlado.

| (k, l) | emparejamientos | redes válidas |
|---|---|---|
| (1,0) (1,1) (2,0) | 2, 24, 60 | 0 |
| (2,1) (3,0) | 3 744, 6 040 | 0 |
| (2,2) (3,1) (4,0) | 316 800, 862 560, 1 190 672 | 0 |
| (1,4) (2,3) (3,2) (4,1) (5,0) | 7 962 624, 53 084 160, 170 323 200, 303 459 072, 387 099 936 | 0 |
| (1,5) (2,4) (3,3) (4,2), con `SYM=1` | 802, 57 384, 3 800 250, 180 103 280 | 0 |
| (1,6) (2,5) (3,4), con `SYM=1` | 25 416, 1 416 820, 77 423 760 | 0 |
| (4,3), con `SYM=1`, repartido en 27 trozos (`FIRST`) | 3 614 901 360 | 0 |
| (5,2), con `SYM=1`, 18 clases de simetría (`FIRST`, `SECOND`) | 138 886 874 400 | 0 |

Con `SYM=1` se cuenta un solo representante por permutación de las semiaristas de cada vértice extra (los recuentos coinciden con los anteriores divididos por 24^l en (2,2), (3,1), (2,3) y (1,4)). Con 6 piezas, los casos (6,0) y (5,1) no se calcularon: los cubren Smith y Thomason. Con 7 piezas están hechos (1,6), (2,5), (3,4), (4,3) y (5,2); (6,1) y (7,0) los cubren Thomason y Smith. **El caso de 7 piezas queda cerrado: ninguna red válida.** El caso (4,3) se repartió según la pareja de la semiarista 0 (variable `FIRST` de `net11.c`); el mismo reparto aplicado a (3,3) reproduce los 3 800 250 emparejamientos.

El caso (5,2) se redujo por simetría (`results/v3/net7_52.txt`). Las copias de T son intercambiables, cada una tiene un grupo de Klein sobre sus polos que conserva el perfil, y los dos vértices extra son intercambiables. Fijando las parejas de las semiaristas 0 y 1 (`FIRST`, `SECOND`) quedan 18 clases representantes, cada una con su multiplicidad `mult`; el total es Σ mult · emparejamientos = 138 886 874 400, de los que se recorrieron 14 880 341 760. Las clases grandes se partieron además en trozos con `MOD`/`REM` (reparto por la tercera pareja). Comprobaciones: las clases simétricas dan recuentos iguales; en (3,3) las sumas sobre `SECOND` reproducen los totales por `FIRST`; los trozos `MOD` de (2,5) suman 1 416 820. `net11.c` lleva también una poda nueva (un vértice extra solo usa su primera semiarista libre), que no cambia los recuentos de (1,5)…(3,4). No hay un recuento independiente del total de (5,2).

**El caso k = 1 es circular.** Una pieza R de grado 4 que cierre una sola copia de T necesita tener un único estado; entonces R + C₄ sería un grafo con un único ciclo hamiltoniano, cuatro vértices de grado 3 en un cuadrilátero y el resto de grado 4: otro par rígido de peso 4.

**Contracción del tramo.** X/s es un enchufe si y solo si X − a y X − b no tienen camino hamiltoniano de x a y. Con N₀ = caminos de X que evitan s y N_a, N_b los de X − a, X − b (`src/c/v3/contr1.c`, m ≤ 11): no hay relación de paridad módulo 2 entre los seis tipos de paso por el vértice contraído; N_a + N_b nunca vale 1, pero ese enunciado en general implicaría Sheehan, así que no es un lema demostrable por separado. N₀ = 0 no implica N_a + N_b = 0.

**Relajación a multigrafos.** Permitiendo cuerdas dobles en F no aparece ningún enchufe de un tramo con m ≤ 13 (202 944 132 lados en m = 13), así que no hay ejemplos con los que ensayar construcciones.

**Conclusión.** Sigue abierto si un enchufe de un tramo da un contraejemplo a Sheehan. Cualquier demostración tiene que usar información de Γ que no está en el perfil (por ejemplo, modificar Γ por dentro), o redes con ocho o más elementos.

## Actualización (2026-12-04): los pares sin corte se explican por la expansión en rombo

**Observación de partida.** En todos los pares sin corte de 2 aristas que alcanzan el mínimo de ciclos buenos para n = 9, 12, 13, 14 (`nocut11_n8_14.txt`), cada tramo a(a+1) lleva las dos cuerdas (a−1)(a+1) y a(a+2): los vértices a−1, a, a+1, a+2 forman un **rombo** (K₄ menos la arista (a−1)(a+2)). En n = 8, 10, 11 hay además otros mínimos sin rombos, pero siempre hay alguno con dos.

**Expansión en rombo.** Sea (F′, H′) un par {1,1} de m vértices y pq uno de sus tramos. Se añaden dos vértices u, w; en H′ se sustituye pq por el camino p–u–w–q, y en F′ se sustituye pq por el camino p–w–u–q. Sale un par {1,1} de m + 2 vértices con el tramo uw en lugar de pq. Expandiendo los dos tramos se obtiene un par (F, H) de n = m + 4 vértices.

**Proposición.** Sea N_SS el número de ciclos hamiltonianos de Γ′ = F′ ∪ H′ que contienen los dos tramos. Para la expansión doble Γ = F ∪ H:

1. todo ciclo hamiltoniano de Γ contiene los dos tramos (el par está en la clase en la que falla C3);
2. #HC(Γ) = 4·N_SS, y el número de ciclos buenos es 4·N_SS − 1;
3. Γ tiene un corte de 2 aristas si y solo si Γ′ tiene un corte de 2 aristas que no usa ningún tramo.

*Demostración.* Los vecinos de u son p, w, q, y los de w son p, u, q. (1) Un ciclo que no use uw pasa por p–u–q y por p–w–q, que forman un 4-ciclo: imposible. (2) Un ciclo hamiltoniano contiene uw y sale de {u, w} hacia p y hacia q, uno por cada lado; así que recorre el rombo como p–u–w–q o como p–w–u–q. Contraer ese camino a la arista pq da un ciclo hamiltoniano de Γ′ por pq, y cada uno de estos se levanta de 2 maneras por rombo. Como todos los ciclos contienen S, el único que conserva las aristas no compartidas de H es H; los demás son buenos. (3) Un corte de 2 aristas no puede separar los vértices de un rombo (haría falta que pq fuera un puente de Γ′, y H′ pasa por pq), así que sus aristas están fuera de los rombos y es un corte de Γ′ que no usa los tramos; el recíproco es inmediato. ∎

Comprobado en Python sobre 300 pares aleatorios y 12 pares con corte (`src/python/v3/test_rombo.py`).

**Consecuencia.** Sea ν(m) el mínimo de N_SS entre los pares de m vértices sin corte de 2 aristas fuera de los tramos, y μ(m) el mínimo entre todos los pares. El mínimo de ciclos buenos entre los pares sin corte de n vértices es ≤ 4·ν(n − 4) − 1. Con `src/c/v3/nss11.c` (`results/v3/nss11_m4_15.txt`):

| m | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| pares | 1 | 2 | 7 | 36 | 232 | 1 778 | 15 361 | 147 684 | 1 565 303 | 18 141 088 | 228 252 646 | 3 098 734 688 |
| μ(m), todos los pares | 2 | 2 | 3 | 4 | 4 | 4 | 4 | 6 | 6 | 6 | 6 | 6 |
| ν(m), sin corte fuera de S | 2 | 2 | 3 | 4 | 4 | 4 | 5 | 7 | 8 | 8 | 8 | 8 |
| 4·ν(m) − 1, en n = m + 4 | 7 | 7 | 11 | 15 | 15 | 15 | 19 | 27 | 31 | 31 | 31 | 31 |

Los recuentos de pares coinciden con los de `near111`. Para n = 8..14 la cota 4·ν(n−4) − 1 **coincide con el mínimo exacto** 7, 7, 11, 15, 15, 15, 19 de `nocut11_n8_14.txt`. Para n = 15 da 27, compatible con «ningún par sin corte tiene menos de 24» (`nocut11_n15_cap24.txt`); no está comprobado que el mínimo sea 27. Para n = 16, 17, 18, 19 da la cota superior 31. (m = 14 y m = 15 se calcularon por posición del segundo tramo y se sumaron.)

**Lo que significa.**
- La tendencia creciente del mínimo sin corte no es un fenómeno independiente: es el crecimiento de ν(m), es decir, del número mínimo de ciclos hamiltonianos por los dos tramos. Y «N_SS ≥ 2 siempre» es exactamente la afirmación C1, que es tan difícil como Sheehan. La línea «pares sin corte» desemboca en C1.
- C1 queda comprobada hasta m = 15 (antes 13), y en versión cuantitativa: μ(m) = 6 para m = 11..15. Ni μ ni ν crecen de m = 12 a m = 15: con estos datos no se puede decir que sigan creciendo.
- Una expansión en rombo nunca es rígida (4·N_SS − 1 ≥ 3): un tramo con sus dos cuerdas cortas siempre da un ciclo bueno local.
- Sigue sin haber argumento que acote ν(m) o μ(m) por debajo para todo m.

## Intento acotado (2026-12-04): modificar un lado por dentro. Resultado negativo

Sea X un lado de un tramo (camino P de x a y, tramo s = ab interior, 2-factor F con F ∩ P = {s}); x, y, a, b tienen grado 3 y el resto grado 4. Se probaron las modificaciones locales que dejan un grafo 4-regular o con solo dos vértices de grado 3 (`src/c/v3/inner1.c`, m = 6..12, 8 563 035 lados; `results/v3/inner1_m6_12.txt`). Notación: N_s = caminos hamiltonianos x…y que contienen s, p_uv = caminos hamiltonianos de u a v, c₁ = coberturas {x…y, a…b}, c₂ = {x…a, y…b}, c₃ = {x…b, y…a}, hc = ciclos hamiltonianos de X.

| modificación | resultado | recuento |
|---|---|---|
| A: vértice nuevo unido a x, y, a, b | 4-regular | hp + p_ab + p_xa + p_xb + p_ya + p_yb ciclos |
| B: añadir la arista xy (puertos no adyacentes) | grado 3 solo en a, b | hc + hp ciclos; p_ab + N_s caminos a…b |
| C: añadir xa, yb (o xb, ya) | 4-regular | hc + p_xa + p_yb + c₁ + c₃ ciclos |
| contraer s (hecho antes) | grado 3 solo en x, y | N_s + N_a + N_b caminos |

**Qué controla hp = 1.** Solo N_s = 1 y N₀ = 0. La única relación exacta entre las cantidades es N_s = c₂ + c₃ (quitar s de un camino da una cobertura, y al revés); no hay ninguna otra relación lineal módulo 2 entre N_s, N₀, los cinco p, las tres c y hc (comprobado sobre todos los lados de m = 8..12). Todas las modificaciones dependen de cantidades fuera de ese control (hc, p_ab, los caminos cruzados, c₁).

**Datos.** Entre los lados de hp bajo (hp ≤ 8), las cantidades no controladas no son pequeñas y no bajan con m: para m = 8..12, la modificación A da al menos 36, 36, 48, 60, 80 ciclos, y hc vale al menos 4, 4, 8, 8, 8. hc = 0 sí ocurre (2 lados con m = 9 y hp = 12; 16 con m = 10 y hp ≥ 16), pero con hp grande: no hay relación entre hp y hc.

**Lo único que queda en limpio (modificación B).** Si X es un enchufe de un tramo con puertos no adyacentes y **sin ciclo hamiltoniano**, entonces X + xy tiene un único ciclo hamiltoniano y es un par rígido de un tramo, así que por el Teorema `thm:onestretch` Sheehan es falsa. Recíprocamente, un par rígido de un tramo menos una arista de H distinta de s es un enchufe de ese tipo. Es decir: Sheehan ⇔ todo enchufe de un tramo con puertos no adyacentes tiene un ciclo hamiltoniano. La distancia entre «existe un enchufe de un tramo» y «Sheehan es falsa» es exactamente hc(X) (y, con puertos adyacentes, los ciclos que evitan xy), y la hipótesis no dice nada sobre ella.

**Conclusión.** Se aplica el criterio de parada: ninguna modificación local se expresa con lo que la hipótesis controla. La línea queda cerrada sin resultado positivo. La tabla de m = 7 (hp, hc) coincide con una fuerza bruta en Python.

## Actualización (2026-12-04): un enchufe de un tramo SÍ refuta Sheehan (vía Brinkmann–De Pauw)

**Teorema (`thm:plugsheehan`, Teorema 8.17 del paper; el lema de empalme es `lem:splice`, 8.16).** Si existe un enchufe de un tramo de m vértices, existe un grafo 4-regular simple con un único ciclo hamiltoniano, de 127 + 55m vértices. Por tanto, si Sheehan se cumple, no hay enchufes de un tramo y, por la Prop. `prop:rigidplug`, **no hay pares rígidos con patrón {1,1} para ningún n**.

Esto contesta la pregunta que quedaba abierta en la sección anterior. La construcción no es nuestra: es la de Brinkmann y De Pauw, *Uniquely hamiltonian graphs for many sets of degrees*, DMTCS 26:3 (2024), arXiv:2304.08946 (`bdp24` en el paper). Lo nuevo es observar que un enchufe de un tramo es una {4}-semilla suya.

**Sus definiciones.** Un *H-plugin* es (P, s, t, v) tal que P − v tiene un único camino hamiltoniano de s a t; es *fuerte* si además P no tiene ninguno. *Empalmar* una arista xy de G (x de grado 3, con vecinos y, x₁, x₂) con P es borrar x, unir x₁ a s y x₂ a t, e identificar v con y.

**Lema 3.1 de [BDP].** Si G tiene un único ciclo hamiltoniano C, xy ∉ C, y se cumple (i) G − y no es hamiltoniano, o (ii) xy está en un triángulo, o (iii) P es fuerte, entonces el empalme tiene un único ciclo hamiltoniano. La demostración solo usa que P − v tiene un único camino s…t: un ciclo del empalme cruza P (a) por un camino hamiltoniano de P − v de s a t (da el único ciclo), (b) por un camino hamiltoniano de P de v a s o a t (daría un ciclo de G con xy), o (c) por un camino hamiltoniano de P de s a t que pasa por v (daría un ciclo de G − y; excluido por (i)–(iii)). El Corolario 3.2 es la versión para caminos, con el caso extra (iv) y ∈ {s, t}.

**Nuestro enchufe es un plugin débil con los grados justos.** Sea X un enchufe de un tramo (puertos x, y, tramo ab) y W = X más un vértice v unido a a y b. X = W − v tiene un único camino hamiltoniano de x a y, así que (W, x, y, v) es un H-plugin. Al empalmarlo en una arista con los dos extremos de grado 3, todos los vértices de la copia quedan de grado 4: x e y pasan de 3 a 4 por las aristas a x₁, x₂; a y b pasan de 3 a 4 por v; v queda con 2 + 2. (Si el tramo está en un extremo, a = x tiene grado 2 y gana dos.) No hace falta nada sobre los recuentos que la rigidez no controla. Tampoco la 3-conexidad que pide su definición de semilla: solo sirve para que el resultado sea 3-conexo, no para la unicidad.

**La cadena (Lema 3.5, Lema 3.6 y Teorema 3.7 de [BDP]).**
1. P⁻ es el grafo de Fleischner de 15 vértices: el ciclo 1…15 más 5–11, 6–15, 1–10, el triángulo 3–8–13 y 2–4, 7–9, 12–14. Tiene dos ciclos hamiltonianos y un único camino hamiltoniano de 1 a 15. Se empalma W en cinco aristas: (x, y) = (10, 1) y (6, 15), caso (iv); y 2–4, 7–9, 12–14, que están en triángulos, caso (ii). Queda un grafo Q con un único camino hamiltoniano de 1 a 15, que no usa 5–11; 5 y 11 tienen grado 3 y el resto 4.
2. Se quita la arista 1–15 y se añade v′ unido a 5 y 11: es un plugin **fuerte** P^str (un camino por v′ daría un camino de Q con 5–11), con 10 + 5m vértices sin contar v′.
3. Dos copias de P⁻ pegadas por un vértice cúbico (el 5) dan un grafo de 28 vértices con un único ciclo hamiltoniano, 6 vértices de grado 4 y 22 de grado 3, cuyas aristas fuera del ciclo en los vértices cúbicos forman un emparejamiento de 11 aristas. Se empalma P^str en las 11: por (iii) el ciclo sigue siendo único, y todos los grados son 4. Vértices: 28 − 11 + 11(10 + 5m) = 127 + 55m.

**Comprobación (`src/python/v3/bdp/`, `results/v3/bdp_seed_check.txt`).**
- `findpm.py`: P⁻ no está dado por aristas en el texto de [BDP] (solo en una figura); se reconstruyó exigiendo sus dos ciclos hamiltonianos y la estructura de grados, y la solución es única.
- `chain.py`: con W construido a partir de lados de un tramo con hp(X) = h (no enchufes, que no existen con m ≤ 15), el paso 1 da **exactamente h⁵** caminos hamiltonianos de 1 a 15, ninguno por 5–11, en los 20 lados de m = 4, 5, 6 y en 12 lados de m = 7 (h de 2 a 10, tramo interior o en el extremo). El recuento depende solo de hp, como predice la demostración; con h = 1 da 1.
- `chain3.py`: el anfitrión de 28 vértices tiene un único ciclo hamiltoniano y el emparejamiento de 11 aristas; P^str − v′ tiene h⁵ caminos y P^str ninguno por v′; la construcción completa es 4-regular simple con 127 + 55m vértices.
- No se contó por fuerza bruta el número de ciclos del grafo final (347 vértices o más); ese paso es el Lema 3.1(iii).

**Qué cambia.**
- El Teorema `thm:pattern11` puede decir: si Sheehan se cumple, no hay pares rígidos con patrón {1,1} (para todo n, con o sin corte). Las cotas n ≥ 32 y «un par rígido de orden ≤ 31 no tiene corte» quedan superadas.
- La Observación `rem:nogo` sigue siendo cierta (ninguna red de hasta 7 piezas de grado 4), pero la salida no era ni «información fuera del perfil» ni «ocho piezas»: era usar un anfitrión con vértices de grado 3 y triángulos.
- El recíproco (Sheehan falsa ⇒ existe un par {1,1} rígido) no está demostrado: la {4}-semilla que [BDP] sacan de un contraejemplo tiene grados 3 y 2 en s, t, y no es un enchufe de un tramo.
- El Problema 4 del paper (¿Sheehan ⇒ ov(n) ≥ 5?) queda reducido a los patrones con s ≤ 4 y al menos dos tramos distintos de {1,1}.

## Actualización (2026-12-04, tercera): los patrones {1,k} también caen

**Corolario (`cor:pattern1k`, 8.18 del paper).** Sea k ≥ 2. Un par rígido con patrón {1,k} de n vértices da un enchufe de un tramo de n − k + 1 o de n − k − 1 vértices. Por tanto, si Sheehan se cumple, no hay pares rígidos con patrón {1,k}; en particular ni {1,2} ni {1,3}.

*Demostración.* Sea uw el tramo unitario y p₀…p_k el largo. Todo ciclo hamiltoniano contiene H∖F (aristas protegidas) y el tramo largo (sus vértices interiores tienen grado 2), luego contiene H − uw y es H: Γ tiene un único ciclo hamiltoniano.
- Si p₀p_k no es arista de Γ: X = Γ sin p₁…p_{k−1} más la arista p₀p_k. Un camino hamiltoniano de p₀ a p_k no usa esa arista, y con el tramo largo da un ciclo de Γ, o sea H. El 2-factor es F con el tramo sustituido por p₀p_k.
- Si p₀p_k es arista: es de F, y C = p₀…p_kp₀ es una componente de F unida al resto solo por dos aristas de H, p₀q₀ y p_kq_k. Y = Γ − C tiene un único camino hamiltoniano de q₀ a q_k y F∖C es su 2-factor. ∎

**Comprobación** (`src/python/v3/test_1k.py`, `results/v3/test_1k.txt`): en los 2 488 pares con k ∈ {2,3}, 7 ≤ n ≤ 10 y el tramo unitario en 01, X (o Y) es un lado de un tramo y su número de caminos entre puertos es el número de ciclos hamiltonianos de Γ.

**Por qué no sigue.** Un enchufe de un tramo tiene peso 4 (cuatro unidades de grado que faltan), justo lo que absorbe un empalme. Los patrones que quedan, {2,2}, {1,1,1}, {1,1,2} y {1,1,1,1}, tienen peso 6 u 8: al quitar un tramo sobran vértices de grado bajo. Además {2,2}, {1,1,2} y {1,1,1,1} tienen pares rígidos con n ≤ 8, así que cualquier argumento debe usar n ≥ 9.
