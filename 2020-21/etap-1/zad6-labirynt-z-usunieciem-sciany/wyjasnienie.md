# Zadanie 6: Labirynt z usunięciem ściany
*Etap I, 2020/21*

## Treść

Labirynt $R\times C$ ($\le100$), start $(0,0)$, cel $(R-1,C-1)$ nieosiągalny. W jednym kroku można usunąć jedną ścianę przylegającą do bieżącej pozycji. Policzyć ściany, których usunięcie umożliwia dojście do celu.

## Pomysł i algorytm

BFS wyznacza region $S$ osiągalny ze startu i region $T$ pól, z których można dojść do celu ($S\cap T=\emptyset$). Ściana spełnia warunek wtedy i tylko wtedy, gdy sąsiaduje (w 4 kierunkach) z polem z $S$ oraz z polem z $T$. Zliczamy takie ściany.

## Krok po kroku (przejście przez kod)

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


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(RC)$.

## Przykład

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

## Pliki

- [`zad6.py`](zad6.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad6.cpp`](zad6.cpp) — rozwiązanie w C++17
- [`zad6.ipynb`](zad6.ipynb) — notebook z objaśnieniem krok po kroku
