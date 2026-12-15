# Zadanie 4: Kwadrat z największą liczbą punktów
*Etap III, 2018/19*

## Treść

Dane $N\le 10^5$ punktów (współrzędne do $10^6$ co do modułu, powtórzenia dozwolone) i bok $M\le 10^5$. Znaleźć maksymalną liczbę punktów w kwadracie $M\times M$ o bokach równoległych do osi (z brzegiem).

## Pomysł i algorytm

Sortujemy punkty po $x$ i utrzymujemy okno $x_j-x_i\le M$. Punkt $(x,y)$ leży w kwadracie z dolnym bokiem $b$ iff $b\in[y-M,y]$. Po kompresji współrzędnych $y$ dodajemy $+1$ na przedziale w drzewie przedziałowym (dodawanie na przedziale, maksimum globalne); przy wyjściu z okna dodajemy $-1$.

## Krok po kroku (przejście przez kod)

Kwadrat o boku M (domknięty, osie równoległe). Punkty sortujemy po x i
przesuwamy okno x_j - x_i <= M. Dolny bok kwadratu wystarczy wybierać spośród
y punktów: punkt (x,y) pokrywają kwadraty z dolnym bokiem w [y-M, y] --
dodajemy +1 na tym przedziale (po kompresji y). Drzewo przedziałowe
(dodawanie na przedziale, maksimum globalne) bez propagacji.

### `rozwiazanie`

```python
def rozwiazanie(m, punkty):
    punkty = sorted(punkty)
    ys = sorted({y for _, y in punkty})
    size = 1
    while size < len(ys):
        size *= 2
    mx = [0] * (2 * size)
    d = [0] * (2 * size)

    def zastosuj(p, v):
        mx[p] += v
        if p < size:
            d[p] += v

    def przebuduj(p):
        p >>= 1
        while p:
            mx[p] = max(mx[2 * p], mx[2 * p + 1]) + d[p]
            p >>= 1

    def dodaj(l, r, v):
        l += size
        r += size + 1
        l0, r0 = l, r - 1
        while l < r:
            if l & 1:
                zastosuj(l, v)
                l += 1
            if r & 1:
                r -= 1
                zastosuj(r, v)
            l >>= 1
            r >>= 1
        przebuduj(l0)
        przebuduj(r0)

    zakres = [(bisect_left(ys, y - m), bisect_left(ys, y)) for _, y in punkty]
    wynik = 0
    i = 0
    for j, (x, _) in enumerate(punkty):
        dodaj(*zakres[j], 1)
        while x - punkty[i][0] > m:
            dodaj(*zakres[i], -1)
            i += 1
        wynik = max(wynik, mx[1])
    return wynik
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N\log N)$.

## Przykład

Wejście:
```
10 3
2 3
0 9
3 7
-2 11
-2 6
-3 3
5 11
0 4
5 5
2 9
```
Wyjście:
```
3
```

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
