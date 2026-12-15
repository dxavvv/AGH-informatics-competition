# Etap I, 2020/21 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Macierz

Macierz $N\times N$ ($N\le1000$) i $M$ operacji: `A S` – obrót o $S$ stopni (wielokrotność $90^\circ$, w prawo), `Q R C` – wartość pola, `U R C V` – zmiana pola *macierzy początkowej* na $V$ (poprzednie obroty obowiązują już na zaktualizowanej macierzy).

**Przykład:** z treści, odpowiedzi `3 1 4 6`.

## Zadanie 2: Połowienie

Tablica $A$ dodatnich liczb ($N,K\le10^6$, $A_i\le10^9$). Można wykonać co najwyżej $K$ operacji $A_i\gets\lfloor A_i/2\rfloor$. Wyznaczyć minimalną sumę.

**Przykład:** `20 7 5 4`, $K=3\Rightarrow$ `17`.

## Zadanie 3: Pary

Element $A_i$ ma parę, jeśli istnieje element $A_j\ne A_i$ z przedziału $[A_i-K,A_i+K]$. Policzyć elementy mające parę ($N,K\le10^6$).

**Przykład:** `5 5 7 9 15 2 15`, $K=3\Rightarrow$ `5`.

## Zadanie 4: Jednokwadratowe liczby pierwsze

Liczbę nazywamy jednokwadratową, gdy iteracja sumy kwadratów cyfr kończy się wynikiem 1. Znaleźć $K$-tą liczbę w przedziale $[L,U]$ ($U\le10^9$), która jest jednocześnie pierwsza i jednokwadratowa, lub $-1$.

**Przykłady:** `1 30 3` $\Rightarrow$ `19`; `12 33 5` $\Rightarrow$ `-1`.

## Zadanie 5: Równanie A+B+C+D=E

Niech $p$ to ciąg liczb pierwszych, $q[i]=p[i]\,p[i+D]$ dla $i<N$ ($N,D\le2500$). Policzyć rozwiązania $A+B+C+D=E$ takie, że $A\le B\le C\le D$ i wszystkie liczby należą do $\{q[0],\dots,q[N-1]\}$.

**Przykłady:** `15 1` $\Rightarrow$ `2`; `2470 0` $\Rightarrow$ `0`.

## Zadanie 6: Labirynt z usunięciem ściany

Labirynt $R\times C$ ($\le100$), start $(0,0)$, cel $(R-1,C-1)$ nieosiągalny. W jednym kroku można usunąć jedną ścianę przylegającą do bieżącej pozycji. Policzyć ściany, których usunięcie umożliwia dojście do celu.

**Przykłady:** z treści $\Rightarrow$ `3` oraz `1`.
