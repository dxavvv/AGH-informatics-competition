# Zadanie 5: Przelot
*Etap III, 2022/23*

## 1. Treść

Układ $N$ planet z listą $E$ bezpośrednich przelotów $(u,v,t)$ (nieskierowanych). Planety leżące przy osobliwościach są połączone zagięciem czasoprzestrzeni – przelot między nimi trwa 0. Znaleźć najkrótszy czas z $A$ do $B$ lub `BRAK`.

## 2. Przykład

Wejście:
```
7 8 3 1 5
0 1 5
1 2 21
1 3 1
2 4 7
3 4 13
3 5 16
4 6 4
5 6 1
0
2
3
```
Wyjście:
```
13
```

## 3. Intuicja

Zagięcie przestrzeni łączy planety przy osobliwościach krawędziami wagi 0 – dodajemy wierzchołek pomocniczy.

## 4. Algorytm

Dodajemy wierzchołek pomocniczy połączony krawędziami o wadze 0 ze wszystkimi planetami przy osobliwościach (przejście $p\to\text{pomocniczy}\to q$ kosztuje 0). Dijkstra z $A$ do $B$.

## 5. Dlaczego to działa

Przejście p→pomocniczy→q kosztuje 0, więc modeluje przelot w czasie zerowym.

## 6. Przykład krok po kroku

W przykładzie z PDF: 1→3 (1), 3→2 przez zagięcie (0), 2→4 (7), 4→6 (4), 6→5 (1) ⇒ razem 13.

## 7. Kod krok po kroku

Planety w pobliżu osobliwości są połączone przelotem w czasie 0. Dodajemy
wierzchołek pomocniczy połączony krawędziami o wadze 0 ze wszystkimi takimi
planetami i uruchamiamy Dijkstrę z A do B.

### `rozwiazanie`

```python
def rozwiazanie(n, krawedzie, osobliwosci, a, b):
    graf = [[] for _ in range(n + 1)]
    for u, v, t in krawedzie:
        graf[u].append((v, t))
        graf[v].append((u, t))
    for p in osobliwosci:
        graf[p].append((n, 0))
        graf[n].append((p, 0))
    dist = [float("inf")] * (n + 1)
    dist[a] = 0
    kopiec = [(0, a)]
    while kopiec:
        d, x = heapq.heappop(kopiec)
        if d > dist[x]:
            continue
        for y, t in graf[x]:
            if d + t < dist[y]:
                dist[y] = d + t
                heapq.heappush(kopiec, (d + t, y))
    return dist[b]
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O((N+E)\log N)$ | $O(N+E)$ |
| Podejście naiwne (Floyd–Warshall) | $O(N^3)$ | – |

**Dlaczego tak:** Dijkstra z kolejką priorytetową; wierzchołek pomocniczy dodaje S krawędzi. Pamięć: lista sąsiedztwa.

Zmienna *n*: N+E.

Dla n = 10⁵ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,7·10⁶ operacji, a podejście naiwne (Floyd–Warshall) – ≈ 1,0·10¹⁵.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Brak drogi ⇒ BRAK.

## Pliki

- [`zad5.py`](zad5.py) – Python
- [`zad5.cpp`](zad5.cpp) – C++17
- [`zad5.ipynb`](zad5.ipynb) – notebook
- [`zad5.pdf`](zad5.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
