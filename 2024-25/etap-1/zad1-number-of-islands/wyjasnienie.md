# Zadanie 1: Number of islands
*Etap I, 2024/25*

## Treść

Dana jest siatka $m\times n$ ($m,n\le500$) z polami morza (`s`) i lądu (`l`). Ruch to przejście na sąsiednie (4 kierunki) pole lądu lub wyjście poza obszar z pola brzegowego. Należy policzyć pola lądu, z których nie można wyjść poza obszar.

## Pomysł i algorytm

Przeszukiwanie wszerz (BFS) rozpoczynamy ze wszystkich pól lądu leżących na brzegu – to pola, z których można wyjść. Oznaczamy wszystkie osiągalne pola lądu. Odpowiedzią jest liczba pól lądu nieoznaczonych.

## Krok po kroku (przejście przez kod)

Liczymy pola lądu, z których nie da się wyjść poza planszę.
BFS od lądów leżących na brzegu; pozostałe lądy są szukane.

### `rozwiazanie`

```python
def rozwiazanie(g):
    m, n = len(g), len(g[0])
    odw = [[False] * n for _ in range(m)]
    q = deque()
    for i in range(m):
        for j in range(n):
            if (i in (0, m - 1) or j in (0, n - 1)) and g[i][j] == "l":
                odw[i][j] = True
                q.append((i, j))
    while q:
        i, j = q.popleft()
        for a, b in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
            if 0 <= a < m and 0 <= b < n and g[a][b] == "l" and not odw[a][b]:
                odw[a][b] = True
                q.append((a, b))
    return sum(g[i][j] == "l" and not odw[i][j] for i in range(m) for j in range(n))
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Czas i pamięć $O(mn)$.

## Przykład

Wejście:
```
4 4
slls
ssls
slss
ssss
```
Wyjście:
```
1
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
