# Zadanie 1: Kwadrat magiczny
*Etap III, 2025/26*

## Treść

Dany jest uszkodzony kwadrat magiczny $N\times N$ ($3\le N\le100$): ktoś zamienił miejscami wartości dwóch pól. Wypisać sumę współrzędnych (wiersz i kolumna, od 0) obu zamienionych pól.

## Pomysł i algorytm

Zamiana nie zmienia sumy wszystkich liczb, więc suma magiczna to $S=\text{suma}/N$. Liczymy sumy wierszy, kolumn i obu przekątnych; „złe” linie to te z sumą $\ne S$. Każde zamienione pole leży na złej linii, więc kandydatów jest $O(N)$. Dla pary kandydatów o wartościach $u\ne v$ aktualizujemy sumy dotkniętych linii o $\pm(v-u)$ i sprawdzamy w $O(1)$, czy wszystkie złe linie są naprawione, a dotknięte linie mają sumę $S$.

## Krok po kroku (przejście przez kod)

Ktoś zamienił miejscami dwa pola poprawnego kwadratu magicznego. Wypisujemy
sumę współrzędnych (wiersz+kolumna, indeksy od 0) obu zamienionych pól.
Suma magiczna S = suma wszystkich / N. Kandydaci to pola leżące na liniach
(wiersz/kolumna/przekątna) o złej sumie; parę sprawdzamy w O(1).

### `rozwiazanie`

```python
def rozwiazanie(a):
    n = len(a)
    s = sum(map(sum, a)) // n
    # linie: wiersze 0..n-1, kolumny n..2n-1, przekątne 2n (główna) i 2n+1
    sumy = [0] * (2 * n + 2)
    for i in range(n):
        for j in range(n):
            sumy[i] += a[i][j]
            sumy[n + j] += a[i][j]
            if i == j:
                sumy[2 * n] += a[i][j]
            if i + j == n - 1:
                sumy[2 * n + 1] += a[i][j]

    def linie(r, c):
        l = [r, n + c]
        if r == c:
            l.append(2 * n)
        if r + c == n - 1:
            l.append(2 * n + 1)
        return l

    zle = {i for i, v in enumerate(sumy) if v != s}
    if not zle:
        return 0
    kandydaci = [(r, c) for r in range(n) for c in range(n)
                 if any(l in zle for l in linie(r, c))]
    for x in range(len(kandydaci)):
        r1, c1 = kandydaci[x]
        for y in range(x + 1, len(kandydaci)):
            r2, c2 = kandydaci[y]
            delta = a[r2][c2] - a[r1][c1]
            if delta == 0:
                continue
            zmiany = {}
            for l in linie(r1, c1):
                zmiany[l] = zmiany.get(l, 0) + delta
            for l in linie(r2, c2):
                zmiany[l] = zmiany.get(l, 0) - delta
            if zle <= zmiany.keys() and all(sumy[l] + d == s for l, d in zmiany.items()):
                return r1 + c1 + r2 + c2
    return -1
```

1. linie: wiersze 0..n-1, kolumny n..2n-1, przekątne 2n (główna) i 2n+1

**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N^2)$ na obliczenie sum plus $O(N^2)$ par kandydatów.

## Przykład

Wejście:
```
4
55 13 19 46
22 40 37 31
34 28 25 43
16 49 52 10
```
Wyjście:
```
5
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
