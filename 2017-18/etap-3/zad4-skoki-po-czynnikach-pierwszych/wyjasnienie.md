# Zadanie 4: Skoki po czynnikach pierwszych
*Etap III, 2017/18*

## 1. Treść

Dana jest tablica $T$ ($N\le 10^6$, $1<T_i\le 10^5$). Z pozycji $i$ można skoczyć na $i+k$, gdzie $k$ jest czynnikiem pierwszym $T_i$ mniejszym od $T_i$. Znaleźć minimalną liczbę skoków z $0$ do $N-1$ lub $-1$. Przykład: $(10,8,25,6,12,21,6,4,5)\to 2$.

## 2. Przykład

Wejście:
```
9
10 8 25 6 12 21 6 4 5
```
Wyjście:
```
2
```

## 3. Intuicja

BFS po skokach o czynniki pierwsze mniejsze od T[i].

## 4. Algorytm

Wyznaczamy sito najmniejszych dzielników pierwszych do $\max T$ i wykonujemy BFS po pozycjach; z każdej pozycji rozważamy co najwyżej 6 różnych czynników pierwszych.

## 5. Dlaczego to działa

BFS daje najmniejszą liczbę skoków.

## 6. Przykład krok po kroku

(10,8,25,6,12,21,6,4,5): 0→5 (skok 5), 5→8 (skok 3) ⇒ 2.

## 7. Kod krok po kroku

Z pozycji i można skoczyć o k do przodu, gdzie k to czynnik pierwszy T[i]
mniejszy od T[i]. Najmniej skoków z 0 do N-1: BFS; czynniki z sita SPF.

### `rozwiazanie`

```python
def rozwiazanie(t):
    n = len(t)
    m = max(t) + 1
    spf = list(range(m))
    for i in range(2, int(m ** 0.5) + 1):
        if spf[i] == i:
            for j in range(i * i, m, i):
                if spf[j] == j:
                    spf[j] = i
    dist = [-1] * n
    dist[0] = 0
    q = deque([0])
    while q:
        i = q.popleft()
        if i == n - 1:
            return dist[i]
        x = t[i]
        while x > 1:
            p = spf[x]
            while x % p == 0:
                x //= p
            if p < t[i] and i + p < n and dist[i + p] < 0:
                dist[i + p] = dist[i] + 1
                q.append(i + p)
    return dist[n - 1]
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(6N+\max T\log\log\max T)$ | $O(N+\max T)$ |
| Podejście naiwne (DFS po wszystkich skokach) | $O(2^N)$ | – |

**Dlaczego tak:** BFS: każdy wierzchołek rozpatrywany raz, ≤6 różnych czynników pierwszych; sito SPF.

Zmienna *n*: N≤10^6.

Dla n = 10⁶ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (DFS po wszystkich skokach) – ≈ 9,9·10³⁰¹⁰²⁹.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Czynnik równy T[i] zabroniony.

## 10. Uwagi

Wejście: N, potem tablica T.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
