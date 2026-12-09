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

## Intento (2026-12-05): el patrón {1,1,1}. Sin resultado; queda acotado el obstáculo

**Estructura.** Sea (F, H) rígido con patrón {1,1,1}, tramos e_i = u_iw_i. Todo ciclo hamiltoniano contiene H∖S, así que es H o se obtiene cambiando dos o tres tramos por cuerdas entre vértices de grado 3; hay a lo sumo dos ciclos, y siempre hay un tramo, digamos e₁, tal que el camino hamiltoniano de u₁ a w₁ es único. Γ tiene **peso 6** (seis vértices de grado 3), no 4.

**Por qué el Teorema `thm:plugsheehan` no se aplica.** El empalme de [BDP] absorbe 4 unidades de grado de la pieza: una en cada terminal y dos en el vértice v. Con Γ de {1,1,1} sobran dos.

**Empalme generalizado (comprobado).** Se usa una pieza con dos vértices de enganche: terminales u₁, w₁, un vértice del anfitrión unido a u₂, w₂ y otro unido a u₃, w₃. Hay tres tipos según el grado del vértice x que se borra: A (grado 4, sus dos vecinos fuera del ciclo son cúbicos y reciben los pares), B (grado 3; un par va a su vecino cúbico y el otro a un vértice de grado 2), C (grado 2; los pares van a dos vértices de grado 2). Para el tipo A basta que G − y, G − y″ y G − y − y″ no sean hamiltonianos y que G − x no tenga cobertura por dos caminos con extremos x₁, x₂, y, y″. `src/python/v3/gsplice.py`: en tres anfitriones y 2 700 empalmes con pares {1,1,1} al azar (no rígidos), el número de ciclos del resultado es exactamente el número de caminos u₁…w₁ de Γ.

**El obstáculo: el peso no baja de 6.** `src/c/v3/host2.c`, `host3.c`, `host4.c` (salida en `results/v3/host111.txt`) recorren todos los grafos con un único ciclo hamiltoniano y grado máximo 4 de 6 a 10 vértices (98 390 con n = 10; etiquetados, con el ciclo fijo):
- anfitriones válidos para cualquier pieza (prueba universal con un K₆ en el lugar de Γ): el peso que queda sin absorber es siempre ≥ 6;
- anfitriones válidos solo para {1,1,1} (se permiten los estados que la rigidez anula): también ≥ 6, y ninguno usa esos estados (los válidos son exactamente los de la prueba universal, contados una vez por cada orientación de u₁, w₁: 288 = 2·144 con n = 8, 1 920 = 2·960 con n = 10; con n = 7 y n = 9 no hay ninguno con sobrante ≤ 6).
Para acabar haría falta dejar peso ≤ 4 (una {4}-semilla). Con un solo empalme en anfitriones de hasta 10 vértices no se consigue.

**Dato lateral.** Los grafos con un único ciclo hamiltoniano y grado máximo 4 tienen peso mínimo 6 para n = 5..10 (histograma completo de pesos con `w6.c`; con peso 6 hay 513 y 1 600 etiquetados para n = 9, 10); ninguno tiene peso 4. Para n = 11, 12, 13 hay 3 960, 11 608 y 28 028 de peso 6; que 6 sea el mínimo está registrado para n = 13 (histograma de una ejecución anterior, copiado en `host111.txt`) y no está registrado para n = 11, 12. (Corregido el 2026-12-05: ver abajo qué forma tienen. Precisado el 2026-12-07.)

**Qué no se ha probado.** Anfitriones con varios empalmes simultáneos (el P⁻ de [BDP] necesita cinco copias y 15 vértices: la búsqueda de un solo empalme no lo habría encontrado en el caso {1,1}), y anfitriones de más de 10 vértices en las pruebas con K₆ (los de tipo A por condiciones llegan a 13).

## Continuación (2026-12-05): varios empalmes y enganche general. Sigue sin salir; tres hechos nuevos

**1. Los estados que la rigidez anula no sirven para nada (lema).** Tómese cualquier red en la que cada polo de cada copia de Γ recibe exactamente una arista hacia el resto, y un ciclo hamiltoniano abstracto de la red: caminos fuera de las copias y, en cada copia, un estado (el emparejamiento de los polos por los que entra y sale, en uno, dos o tres segmentos). Si en ese ciclo una copia está en un estado que la rigidez obliga a ser vacío, entonces hay otro ciclo abstracto, con los mismos caminos fuera de esa copia, en el que esa copia está en un estado que no es el deseado y que es no vacío o no controlado (la rigidez no dice si es vacío).
- Dos segmentos {u_i…u_j, w_i…w_j} (el tipo de dos segmentos que la rigidez anula): fuera, el camino que sale de u_j no puede volver a u_i (cerraría un ciclo), así que hay dos casos. Si los caminos de fuera unen u_j con w_j y w_i con u_i, vale también {u_i…w_j, w_i…u_j}, que existe (es H − e_i − e_j); si unen u_j con w_i y w_j con u_i, vale {u_i…w_i, u_j…w_j}, que la rigidez no controla.
- Tres segmentos (la rigidez anula los emparejamientos M, distintos del de H, tales que M ∪ S es un solo hexágono): los caminos de fuera dan un emparejamiento N de los seis polos. Si N = S, vale el emparejamiento de H, que existe. Si no, hay un tramo e_i = u_iw_i fuera de N; sea N = {u_ia, w_ib, cd}. Los dos emparejamientos {ac, bd} y {ad, bc} de los otros cuatro polos evitan N, y cualquiera de ellos junto con el segmento u_i…w_i cierra con N un solo ciclo. Ese estado tiene un segmento de u_i a w_i, así que con S no forma un hexágono: no controlado.
- Varias copias: se aplica copia a copia. Cada sustitución deja una copia menos en estado anulado y no toca las demás, así que al final queda un ciclo abstracto sin ninguna copia en estado anulado y con al menos una fuera del estado deseado.

Consecuencia: el criterio de los programas («todo ciclo tiene todas las copias en el estado deseado, o alguna en un estado anulado») acepta exactamente los mismos enganches que el criterio «todo ciclo tiene todas las copias en el estado deseado». Es decir, una construcción por enganche de polos que solo use lo que la rigidez garantiza para un par {1,1,1} (y lo mismo para {1,1}, con el caso de dos segmentos) solo puede usar «el camino hamiltoniano de u₁ a w₁ es único». Es lo que hace [BDP] con el enchufe de un tramo. El lema no dice nada de una Γ concreta en la que algún estado no controlado resulte vacío. Comprobación de que el programa cumple el lema: entre los 15 660 enganches válidos con n = 9 y los 12 480 con n = 8 (sobrante ≤ 6), ninguno usa un estado anulado (`host7.c`, que además coincide con la versión explícita con K₆ en 4 616 808 enganches de n = 7, sobrante ≤ 8).

**2. Búsquedas (todas negativas).**
- Una pieza, enganche general (u₁, w₁ a los extremos de una arista del ciclo borrada o a los vecinos en el ciclo de un vértice borrado; cada uno de los otros cuatro polos a cualquier vértice con grado libre): anfitriones de 5 a 10 vértices, 496 282 560 enganches con n = 10; ninguno deja peso ≤ 4. Esta búsqueda es exhaustiva dentro de ese modelo.
- Varias piezas a la vez, cada una como empalme generalizado (se borra x; u₁, w₁ a sus vecinos en el ciclo; u₂, w₂ a un mismo vértice y; u₃, w₃ a un mismo vértice y″), con los vértices borrados no adyacentes entre sí y los vértices de enganche no borrados (por grados caben a lo sumo ⌊n/3⌋ piezas; el tope de 6 del programa no se alcanza): anfitriones de 5 a 11 vértices (793 332 con n = 11); ninguna familia deja peso ≤ 4. `host6.c` usa piezas abstractas y reproduce los 288 enganches de n = 8 de la versión explícita.
  **Restricciones de esta búsqueda (heurísticas, no rigurosas).** `host6.c` solo combina sitios que (a) son válidos por separado (prefiltro de un sitio: una familia puede ser válida sin que lo sea cada sitio suelto, porque otra pieza puede cortar el ciclo que estorba) y (b) caben por grados por separado, lo mismo que cada prefijo de la familia en el orden de enumeración (borrar un vecino por una cuerda baja un grado, así que la condición no es monótona). `host8.c` permite quitarlas: `NOPRE=1` quita (a) y `EXH=1` quita (a) y (b). Estado (2026-12-07): con `EXH=1`, pieza débil y fuerte, n = 5..9, ninguna familia deja peso ≤ 4 y las familias válidas con sobrante ≤ 8 son exactamente las mismas que con las restricciones; con `NOPRE=1` y n = 10 tampoco hay ninguna con peso ≤ 4, el mínimo sigue siendo 6 con los mismos casos, pero aparecen más familias de sobrante 8 (débil: 169 760 en vez de 91 920); con `EXH=1` y n = 10 pasa lo mismo: ninguna con peso ≤ 4, mínimo 6 con los mismos casos, y todavía más familias de sobrante 8 (318 060 débil, 648 700 fuerte; todas las nuevas tienen cuatro vértices de grado 2). Los resultados de n = 12, y los de n = 11 con la pieza débil, solo existen con las restricciones (a) y (b); n = 11 con la pieza fuerte está hecho sin ellas (ver abajo).

**3. Forma de los grafos de peso 6 (`w6.c`).** Para n = 5..12, todo grafo con un único ciclo hamiltoniano, grado máximo 4 y peso 6 tiene **al menos dos vértices de grado 2** (patrones 2,2,3,3 y 2,2,2). No hay ninguno con seis vértices cúbicos ni con un vértice de grado 2 y cuatro cúbicos. Esto importa porque un par rígido {1,1,1} da uno de estos últimos: Γ más un vértice z unido a u₁ y w₁ tiene un único ciclo hamiltoniano, z de grado 2 y cuatro vértices cúbicos. Así que:
- no hay pares rígidos {1,1,1} con n ≤ 11 por esta vía (ya se sabía hasta 13 por el recorrido de pares);
- la pregunta natural es más general que {1,1,1}: **¿todo grafo con un único ciclo hamiltoniano, grado máximo 4 y peso 6 tiene al menos dos vértices de grado 2?** Para peso 4 la pregunta análoga («no existe ninguno») se sigue casi siempre de Sheehan por [BDP]; para peso 6 no sabemos.

**Qué queda sin explorar.** La construcción de [BDP] tiene dos etapas: primero convierte la pieza débil en una fuerte (sin bajar el peso) y después la empalma sin condiciones. Nuestras búsquedas piden bajar el peso en una sola etapa. La versión en dos etapas para peso 6 necesita, además de lo de [BDP], excluir las coberturas por dos caminos que entran por un enganche y salen por el otro (caso 5c de la sección anterior), y no hemos encontrado una razón local (tipo triángulo) que lo garantice.

## Comprobación de la versión en dos etapas (2026-12-05/07). Negativa en todo lo probado

**Qué da el truco de [BDP] con dos enganches.** [BDP, Remark 3.4(ii)]: si G* tiene un único camino hamiltoniano de s a t y ab es una arista fuera de ese camino, G* + v~{a,b} es fuerte, porque un camino por v daría uno por ab. Con dos enganches, la pieza es R = G* + v~{a,b} + v′~{c,d}, con ab y cd aristas fuera del camino y a, b, c, d cúbicos. Estados de R (según cuántas aristas hacia R usa cada enganche):
- (0,0): solo el camino único. Es el estado deseado.
- (2,0), (0,2) y (2,2) con s y t como extremos: imposibles (darían un camino hamiltoniano s–t de G* por ab o por cd). Aquí se usa que los dos polos de cada par van al mismo vértice: en un ciclo hamiltoniano de la red, y une a con b (e y″ une c con d), y como el ciclo es uno solo, los segmentos de la pieza más ab (y cd) forman un único camino de s a t que cubre G*.
- (2,0), (0,2) y (2,2) sin s ni t: no aparecen en ningún ciclo hamiltoniano de la red, porque cerrarían un ciclo que no pasa por el resto del anfitrión.
- (1,0), (0,1) y (1,1) sin s y t como extremos (un camino hamiltoniano de G* de s o t a un polo de enganche, o entre un polo de cada enganche): G* no los excluye. En el tipo A (x adyacente a y e y″) los excluye el anfitrión, porque darían un segundo ciclo hamiltoniano por las aristas xy, xy″; en los tipos B y C no hay esa razón. Los programas no suponen nada: los cuentan como estados no permitidos.
- **Siguen posibles:** (1,1) con s y t (dos caminos con extremos s, t, a′, c′, con a′ ∈ {a, b} y c′ ∈ {c, d}: entran por un enganche y salen por el otro) y (1,2), (2,1) (dos segmentos que, con ab o con cd, dan un camino de s o t a un polo del otro enganche que pasa por esa arista). También se cuentan como no permitidos.
En resumen, `host8.c` y `gs.c` con `STRONG=1` dan por vacíos exactamente los estados de tres segmentos y los de dos segmentos con polos {s, t, a, b} o {s, t, c, d}; el estado deseado es un segmento de s a t; todo lo demás invalida la familia.
Así que la pieza «fuerte» de [BDP] no hace el empalme incondicional cuando hay dos enganches. La afirmación de la sección anterior era correcta, y además faltaba citar los estados (1,2), (2,1).

**Segunda etapa con esa pieza (`host8.c`, STRONG=1).** Hay más familias válidas que con la pieza débil (n = 10, sobrante ≤ 8: 176 040 frente a 91 920 con el prefiltro de un sitio; 284 640 frente a 169 760 sin él), pero el sobrante mínimo es el mismo, 6. Con sobrante 6: n = 8, 288 familias con las dos piezas; n = 9, ninguna (el mínimo es 8); n = 10, 2 240 con la fuerte frente a 1 920 con la débil (las 1 680 con dos vértices de grado 2 y dos cúbicos son comunes; con tres vértices de grado 2 hay 560 frente a 240). (Corregido el 2026-12-07: antes decía «el mismo número de casos».) Hasta 11 vértices ninguna familia deja peso ≤ 4; para n ≤ 10 también sin restricciones. Para n = 11 con la pieza fuerte también sin restricciones (añadido el 2026-12-07): `src/audit111/host8x.c`, que enumera todas las familias que caben por grados en conjunto, probó 12 365 313 840 familias sobre los 793 332 anfitriones y ninguna deja peso ≤ 4. Con la pieza débil, n = 11 sigue solo con la búsqueda restringida.

**Primera etapa.** La pieza fuerte exige un resultado de peso 6 con un vértice de grado 2 y cuatro cúbicos unidos dos a dos por aristas fuera del ciclo. Entre las familias válidas con pieza débil (n ≤ 10, sobrante ≤ 8, con las restricciones y sin ellas) no aparece nunca: el sobrante tiene siempre al menos dos vértices de grado 2. Como grafo suelto tampoco existe para 5 ≤ n ≤ 13 (`w6.c`: ningún grafo de peso 6 tiene un solo vértice de grado 2; 28 028 grafos de peso 6 con n = 13).

**Análogo exacto en P⁻ (`gs.c`, `src/python/v3/pm111/`).** Anfitrión: P⁻ con la arista 1–15 sustituida por 1–z–15, más vértices de grado 2 añadidos subdividiendo aristas del ciclo (cada empalme de tipo B necesita uno). Objetivo: cinco empalmes en los pares de [BDP] (1–10, 6–15, 2–4, 7–9, 12–14) que dejen z, 5 y 11, es decir, una pieza fuerte ordinaria de [BDP].
- Con 0 o 1 vértice añadido: ningún empalme válido (24 y 1 248 sitios, pieza débil y fuerte).
- Con 2 (22 576 sitios): 148 válidos (192 con la fuerte), todos con sobrante 14. En todos, uno de los enganches es un vértice de grado 2 que, una vez borrado x, tiene un vecino de grado 2, lo que fuerza al ciclo a pasar por él. En 136 (180 con la fuerte) ese vecino ya tiene grado 2 en el anfitrión (otro añadido, o z); en los 12 restantes es el vecino de x por la cuerda, que queda de grado 2 al borrar x, con los dos añadidos a sus lados. (Corregido el 2026-12-07 con `pm3.py`: antes decía que el vecino era siempre otro añadido o z.)
- Con 5 añadidos en cadenas (510 anfitriones), búsqueda con poda: hay familias válidas de uno y dos sitios (1 922 y 1 904 débil; 2 754 y 4 856 fuerte), ninguna de tres (entre las bien definidas; ver el aviso de abajo).
- Sin poda (la poda no es rigurosa): las 122 880 familias de cinco sitios de cada anfitrión, con pieza fuerte. **Resultado: de las 62 668 800 familias generadas en los 510 anfitriones, solo 16 604 160 están bien definidas (ver el aviso siguiente); entre esas, ninguna válida** (`pm5.py`). Las otras 46 064 640 quedan sin probar.
- Aviso sobre las familias de cinco sitios (2026-12-07). En 46 064 640 de las 62 668 800 familias (510 × 122 880) hay dos vértices borrados adyacentes en el ciclo (1–2, 6–7, 9–10 o 14–15, cuando no hay vértices añadidos entre ellos), de modo que un polo quedaría enganchado a un vértice borrado. El modelo no cubre ese caso (haría falta unir polos de dos piezas) y `gs.c` lo evaluaba como si el vértice borrado siguiera ahí, con una respuesta sin significado; desde hoy responde «invalid». Las familias bien definidas son 16 604 160 (entre 6 y 18 de las 32 elecciones de vértices borrados, según el anfitrión). La búsqueda sin poda se hizo con el `gs` anterior: su resultado negativo («ninguna válida» entre 62 668 800) vale solo para las 16 604 160 familias bien definidas. Las familias con vértices borrados adyacentes se probaron después con un comprobador independiente que une los polos de las dos piezas (`src/audit111/gs2.c`, `pm5true.py`): **46 064 640 familias, pieza fuerte, ninguna válida.** Ese comprobador coincide con la fuerza bruta (K₆ explícito) en 1 800 familias de dos y tres sitios, entre ellas un ejemplo de dos sitios adyacentes que es válido y que el `gs` anterior daba por malo (`src/audit111/example_adjacent.txt`), y con `gs` en 48 900 familias sin adyacencias de dos a cinco sitios; no hay validación por fuerza bruta con cuatro o cinco sitios. En la búsqueda con poda los niveles de uno y dos sitios no se ven afectados (los pares 1–10 y 6–15 no dan vértices borrados adyacentes).

**Varios empalmes, n = 12 (`host6.c`, pieza débil, búsqueda restringida).** 6 939 118 anfitriones, 15 902 040 familias candidatas, ninguna deja peso ≤ 4.

**Conclusión.** En todo lo probado, la vía de los empalmes no baja de peso 6 para el patrón {1,1,1}, ni en una etapa ni en dos. Es evidencia de cálculo, no una demostración de imposibilidad. Alcance: una pieza con enganche general, exhaustivo hasta 10 vértices; varias piezas, exhaustivo dentro del modelo hasta 10 vértices (débil y fuerte) y con las restricciones (a), (b) hasta 12 (débil) y 11 (fuerte); en P⁻, solo los sitios y anfitriones descritos (las 62 668 800 familias de cinco sitios, las de vértices borrados adyacentes con el comprobador de la auditoría). Quedan fuera anfitriones mayores, enganches con los dos polos de un tramo en vértices distintos cuando hay varias piezas, y piezas enganchadas entre sí en los anfitriones pequeños.

**Auditoría (2026-12-07).** Una reimplementación independiente (`src/audit111/`: K₆ explícito y fuerza bruta en C y en Python) reproduce el número de anfitriones para n = 5..10, las familias válidas para n = 6..9, los enganches generales de n = 7 y 8, los grafos de peso 6 para n = 8..10 y los sitios individuales en P⁻. Encontró tres errores, ya corregidos arriba: las familias con vértices borrados adyacentes en P⁻, el filtro de grados de `host6.c`/`host8.c` (que descartaba familias válidas; de ahí la opción EXH=1), y tres frases de estas notas.
