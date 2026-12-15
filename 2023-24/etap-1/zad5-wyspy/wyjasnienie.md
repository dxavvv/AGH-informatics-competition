# Zadanie 5: Wyspy
*Etap I, 2023/24*

## Treść

Wyspy $0..N-1$ ($7\le N\le50$) połączone są lotami (koszt 8), promami (5) i mostami (1); macierz kosztów jest symetryczna, 0 oznacza brak połączenia. Znaleźć najtańszą trasę z $A$ do $B$, w której na każdej wyspie pośredniej zmienia się środek transportu, lub $-1$.

**Przykład:** z wyspy 5 do 2 $\Rightarrow$ `13` (prom 5, samolot 8).

## Pomysł i algorytm

Algorytm Dijkstry na grafie stanów $(v,\text{ostatni typ})$. Typ połączenia jednoznacznie wynika z kosztu (8/5/1). Z $(v,t)$ idziemy krawędzią o koszcie $c\ne t$ do $(u,c)$. Na starcie $t=0$ (dowolny typ). Wynik: pierwszy wyjęty stan z wyspą $B$.

## Krok po kroku (przejście przez kod)

Najtańsza trasa A -> B, w której na każdej wyspie pośredniej zmieniamy
środek transportu (koszt 8 = samolot, 5 = prom, 1 = most).
Dijkstra po stanach (wyspa, ostatni środek transportu).

### `rozwiazanie`

```python
def rozwiazanie(n, a, b, mac):
    INF = float("inf")
    dist = {}
    kopiec = [(0, a, 0)]  # (koszt, wyspa, ostatni koszt/środek; 0 = start)
    while kopiec:
        d, v, ost = heapq.heappop(kopiec)
        if (v, ost) in dist:
            continue
        dist[(v, ost)] = d
        if v == b:
            return d
        for u in range(n):
            c = mac[v][u]
            if c and c != ost:  # zmiana środka transportu
                heapq.heappush(kopiec, (d + c, u, c))
    return -1
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(9N^2\log N)$.

## Przykład

Wejście:
```
7
5
2
0 5 1 8 0 0 0
5 0 0 1 0 8 0
1 0 0 8 0 0 8
8 1 8 0 5 0 1
0 0 0 5 0 1 0
0 8 0 0 1 0 5
0 0 8 1 0 5 0
```
Wyjście:
```
13
```

## Pliki

- [`zad5.py`](zad5.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad5.cpp`](zad5.cpp) — rozwiązanie w C++17
- [`zad5.ipynb`](zad5.ipynb) — notebook z objaśnieniem krok po kroku
