# Zadanie 6: Labirynt z usunięciem ściany
*Etap I, 2020/21*

## 1. Treść

Labirynt $R\times C$ ($\le100$), start $(0,0)$, cel $(R-1,C-1)$ nieosiągalny. W jednym kroku można usunąć jedną ścianę przylegającą do bieżącej pozycji. Policzyć ściany, których usunięcie umożliwia dojście do celu.

## 2. Przykład

Wejście:
```
4 6
..##..
..##..
...#..
..##..
```
Wyjście:
```
1
```

## 3. Intuicja

Usunięcie ściany łączy region osiągalny ze startu S z regionem T, z którego da się dojść do celu.

## 4. Algorytm

BFS wyznacza region $S$ osiągalny ze startu i region $T$ pól, z których można dojść do celu ($S\cap T=\emptyset$). Ściana spełnia warunek wtedy i tylko wtedy, gdy sąsiaduje (w 4 kierunkach) z polem z $S$ oraz z polem z $T$. Zliczamy takie ściany.

## 5. Dlaczego to działa

Ściana pomaga wtedy i tylko wtedy, gdy graniczy jednocześnie z polem z S i polem z T (S∩T=∅).

## 6. Przykład krok po kroku

Jeśli cel jest otoczony ścianami, każda ściana przylegająca jednocześnie do S i T jest liczona.

## 7. Kod krok po kroku

Cel jest nieosiągalny. Liczymy ściany, których usunięcie łączy region
osiągalny ze startu (S) z regionem, z którego da się dojść do celu (T):
ściana musi sąsiadować zarówno z polem z S, jak i z polem z T.

### `region`

```python
def region(g, r0, c0):
    h, w = len(g), len(g[0])
    odw = {(r0, c0)}
    q = deque([(r0, c0)])
    while q:
        r, c = q.popleft()
        for a, b in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
            if 0 <= a < h and 0 <= b < w and g[a][b] == "." and (a, b) not in odw:
                odw.add((a, b))
                q.append((a, b))
    return odw
```

### `rozwiazanie`

```python
def rozwiazanie(g):
    h, w = len(g), len(g[0])
    s = region(g, 0, 0)
    t = region(g, h - 1, w - 1)
    wynik = 0
    for r in range(h):
        for c in range(w):
            if g[r][c] != "#":
                continue
            sas = [(r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)]
            if any(x in s for x in sas) and any(x in t for x in sas):
                wynik += 1
    return wynik
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(R\cdot C)$ | $O(R\cdot C)$ |
| Podejście naiwne (dla każdej ściany osobny BFS) | $O((RC)^2)$ | – |

**Dlaczego tak:** Dwa BFS (od startu i od celu) po O(RC) pól, potem jeden przegląd ścian. Pamięć: dwie tablice odwiedzonych.

Zmienna *n*: R·C – liczba pól.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁴ operacji, a podejście naiwne (dla każdej ściany osobny BFS) – ≈ 1,0·10⁸.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Cel już osiągalny (nie dotyczy zadania); ściany na obrzeżu.

## Pliki

- [`zad6.py`](zad6.py) – Python
- [`zad6.cpp`](zad6.cpp) – C++17
- [`zad6.ipynb`](zad6.ipynb) – notebook
- [`zad6.pdf`](zad6.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
