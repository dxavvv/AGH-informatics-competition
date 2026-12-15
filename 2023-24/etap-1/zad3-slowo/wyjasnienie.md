# Zadanie 3: Słowo
*Etap I, 2023/24*

## Treść

Słowo z małych liter ($3\le N\le100$) tniemy na co najmniej dwa kawałki, z których każdy zawiera samogłoskę. Policzyć liczbę sposobów cięcia. Przyjęto samogłoski `a,e,i,o,u,y`.

**Przykład:** `ocena` $\Rightarrow$ `8`.

## Pomysł i algorytm

DP: $f[i]$ – liczba podziałów prefiksu długości $i$ na kawałki z samogłoską, $f[0]=1$, $f[i]=\sum_{j<i,\ s[j..i)\text{ ma samogłoskę}}f[j]$. Wynik $f[N]-1$ (odejmujemy podział na jeden kawałek). Wyniki sięgają $2^{98}$: w C++ `unsigned __int128`.

## Krok po kroku (przejście przez kod)

Liczba podziałów słowa na >= 2 kawałki, z których każdy ma samogłoskę.
Samogłoski: a, e, i, o, u, y (jak w języku polskim).

### `rozwiazanie`

```python
def rozwiazanie(s):
    n = len(s)
    f = [0] * (n + 1)  # f[i] = liczba podziałów prefiksu długości i
    f[0] = 1
    for i in range(1, n + 1):
        for j in range(i):
            if any(c in SAMOGLOSKI for c in s[j:i]):
                f[i] += f[j]
    return f[n] - 1  # odejmujemy "podział" na jeden kawałek
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Czas $O(N^3)$ (lub $O(N^2)$ ze skumulowaną informacją o samogłoskach).

## Przykład

Wejście:
```
ocena
```
Wyjście:
```
8
```

## Uwagi

Samogłoski to a, e, i, o, u, y (przyjęta interpretacja treści).

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
