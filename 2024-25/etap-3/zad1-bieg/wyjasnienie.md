# Zadanie 1: Bieg
*Etap III, 2024/25*

## 1. Treść

Graf nieskierowany ($V\le500$, $E\le5000$) z czasami przejścia $w$ minut. We wioskach o numerach podzielnych przez 7 jest napój: po jego wypiciu czas dalszej drogi skraca się 10-krotnie (kolejne napoje nic nie zmieniają). Wyznaczyć najkrótszy czas z $s$ do $t$ z dokładnością do 0,1 minuty.

## 2. Przykład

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

## 3. Intuicja

Stan = (wieś, czy napój wypity). Wypicie zmienia koszt wszystkich dalszych krawędzi 10-krotnie.

## 4. Algorytm

Dijkstra na grafie stanów (wieś, flaga „napój wypity”). Wchodząc do wsi o numerze podzielnym przez 7 ustawiamy flagę. Krawędź kosztuje $w$ (z flagą) lub $10w$ (bez), liczone w dziesiątych częściach minuty – arytmetyka całkowita bez błędów zmiennoprzecinkowych. Wynik: $\min(dist[t][0],dist[t][1])/10$ z jedną cyfrą po przecinku.

## 5. Dlaczego to działa

Koszty w dziesiątych częściach minuty (całkowite), więc Dijkstra jest dokładna.

## 6. Przykład krok po kroku

Droga 4→2→0→1→6: 6+8+11/10+12/10=16.3.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(E\log V)$ | $O(V+E)$ |
| Podejście naiwne (przeszukanie wszystkich ścieżek) | $O(V!)$ | – |

**Dlaczego tak:** Dijkstra na grafie stanów 2V wierzchołków, 2E krawędzi, kolejka priorytetowa. Pamięć: lista sąsiedztwa.

Zmienna *n*: E – liczba krawędzi.

Dla n = 5000 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 6,1·10⁴ operacji, a podejście naiwne (przeszukanie wszystkich ścieżek) – ≈ 4,2·10¹⁶³²⁵.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Wsie 0 i inne wielokrotności 7 mają napój; pierwszy napój to ten, który liczy się.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
