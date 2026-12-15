# Zadanie 4: Skoki po czynnikach pierwszych
*Etap III, 2017/18*

## Treść

Dana jest tablica $T$ ($N\le 10^6$, $1<T_i\le 10^5$). Z pozycji $i$ można skoczyć na $i+k$, gdzie $k$ jest czynnikiem pierwszym $T_i$ mniejszym od $T_i$. Znaleźć minimalną liczbę skoków z $0$ do $N-1$ lub $-1$. Przykład: $(10,8,25,6,12,21,6,4,5)\to 2$.

## Pomysł i algorytm

Wyznaczamy sito najmniejszych dzielników pierwszych do $\max T$ i wykonujemy BFS po pozycjach; z każdej pozycji rozważamy co najwyżej 6 różnych czynników pierwszych.

## Krok po kroku (przejście przez kod)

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


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N\cdot 6+\max T\log\log\max T)$.

## Przykład

Wejście:
```
9
10 8 25 6 12 21 6 4 5
```
Wyjście:
```
2
```

## Uwagi

Wejście: N, potem tablica T.

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
