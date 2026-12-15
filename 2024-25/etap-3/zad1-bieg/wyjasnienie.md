# Zadanie 1: Bieg
*Etap III, 2024/25*

## Treść

Graf nieskierowany ($V\le500$, $E\le5000$) z czasami przejścia $w$ minut. We wioskach o numerach podzielnych przez 7 jest napój: po jego wypiciu czas dalszej drogi skraca się 10-krotnie (kolejne napoje nic nie zmieniają). Wyznaczyć najkrótszy czas z $s$ do $t$ z dokładnością do 0,1 minuty.

## Pomysł i algorytm

Dijkstra na grafie stanów (wieś, flaga „napój wypity”). Wchodząc do wsi o numerze podzielnym przez 7 ustawiamy flagę. Krawędź kosztuje $w$ (z flagą) lub $10w$ (bez), liczone w dziesiątych częściach minuty – arytmetyka całkowita bez błędów zmiennoprzecinkowych. Wynik: $\min(dist[t][0],dist[t][1])/10$ z jedną cyfrą po przecinku.

## Krok po kroku (przejście przez kod)

Po wypiciu napoju (we wsi o numerze podzielnym przez 7, pierwszej takiej na
trasie) czas dalszej drogi maleje 10-krotnie. Dijkstra po stanach
(wieś, czy napój wypity); czasy w dziesiątych częściach minuty (całkowite).

### `rozwiazanie`

```python
def rozwiazanie(v, krawedzie, s, t):
    graf = [[] for _ in range(v)]
    for a, b, w in krawedzie:
        graf[a].append((b, w))
        graf[b].append((a, w))
    INF = float("inf")
    dist = [[INF, INF] for _ in range(v)]
    start_flaga = 1 if s % 7 == 0 else 0
    dist[s][start_flaga] = 0
    kopiec = [(0, s, start_flaga)]
    while kopiec:
        d, x, f = heapq.heappop(kopiec)
        if d > dist[x][f]:
            continue
        for y, w in graf[x]:
            nf = f or (y % 7 == 0)
            nd = d + (w if f else 10 * w)  # koszt w dziesiątych minuty
            if nd < dist[y][nf]:
                dist[y][nf] = nd
                heapq.heappush(kopiec, (nd, y, nf))
    return min(dist[t])
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(E\log V)$.

## Przykład

Wejście:
```
7 9 4 6
0 1 11
0 2 8
0 5 20
1 3 9
1 6 12
2 3 5
2 4 6
4 5 10
5 6 7
```
Wyjście:
```
16.3
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
