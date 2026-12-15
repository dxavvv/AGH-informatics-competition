# Zadanie 3: Skok
*Etap III, 2024/25*

## Treść

Poprzeczkę można ustawić na wysokość $1..H$ ($150\le H\le250$); zawodnik ma co najwyżej $N<20$ nieudanych prób (zrzutek). Wyznaczyć minimalną liczbę skoków w najgorszym przypadku potrzebną do ustalenia maksymalnej pokonywalnej wysokości.

**Przykład:** `200 2` $\Rightarrow$ `20`.

## Pomysł i algorytm

To klasyczne zadanie o jajkach i piętrach. Niech $f(m,e)$ to liczba wysokości, które można rozróżnić $m$ skokami przy $e$ zrzutkach: $f(m,e)=f(m-1,e)+f(m-1,e-1)+1$, $f(0,\cdot)=f(\cdot,0)=0$. Szukamy najmniejszego $m$ z $f(m,N)\ge H$. Dla $N=2$: $m(m+1)/2\ge200\Rightarrow m=20$.

## Krok po kroku (przejście przez kod)

Wariant zadania o jajkach: wysokość 1..H, co najwyżej N nieudanych prób.
f(m, e) = liczba wysokości rozróżnialnych m skokami przy e zrzutkach:
f(m, e) = f(m-1, e) + f(m-1, e-1) + 1. Szukamy najmniejszego m z f(m, N) >= H.

### `rozwiazanie`

```python
def rozwiazanie(h, n):
    f = [0] * (n + 1)  # f[e] dla bieżącego m
    m = 0
    while f[n] < h:
        m += 1
        for e in range(n, 0, -1):
            f[e] = f[e] + f[e - 1] + 1
    return m
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(m\cdot N)$, $m\le H$.

## Przykład

Wejście:
```
200 2
```
Wyjście:
```
20
```

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
