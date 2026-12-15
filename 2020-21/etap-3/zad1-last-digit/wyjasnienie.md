# Zadanie 1: Last Digit
*Etap III, 2020/21*

## Treść

Dla danej liczby $S\le 10^{18}$ znaleźć liczbę $X$ taką, że $X+\lfloor X/10\rfloor+\lfloor X/100\rfloor+\dots=S$. Jeśli takiej liczby nie ma, wypisać $-1$. Przykład: $1370\to 1234$.

## Pomysł i algorytm

Funkcja $g(X)=\sum_k \lfloor X/10^k\rfloor$ jest ściśle rosnąca, więc rozwiązanie jest jedyne i znajdujemy je wyszukiwaniem binarnym w $[1,S]$; na końcu sprawdzamy $g(X)=S$.

## Krok po kroku (przejście przez kod)

Szukamy X takiego, że X + X//10 + X//100 + ... = S. Funkcja g(X) jest ściśle
rosnąca, więc stosujemy wyszukiwanie binarne w [1, S]; brak -> -1.

### `g`

```python
def g(x):
    s = 0
    while x:
        s += x
        x //= 10
    return s
```


### `rozwiazanie`

```python
def rozwiazanie(s):
    lo, hi = 1, s
    while lo < hi:
        mid = (lo + hi) // 2
        if g(mid) >= s:
            hi = mid
        else:
            lo = mid + 1
    return lo if g(lo) == s else -1
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(\log S\cdot\log S)$.

## Przykład

Wejście:
```
1370
```
Wyjście:
```
1234
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
