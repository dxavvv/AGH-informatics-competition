# Zadanie 2: Zgodny sąsiad
*Etap I, 2023/24*

## Treść

Liczby są zgodne, gdy dzielą się przez te same liczby pierwsze (mają ten sam zbiór dzielników pierwszych), np. $(6,24)$, $(40,50)$. Ciąg: $A_{n+1}=(3A_n)\bmod53$. Tablica $N\times N$ ($N\le1000$) jest wypełniona wierszami wyrazami ciągu, $A_1\in[1,100]$. Policzyć pola mające co najmniej jednego zgodnego sąsiada (4 kierunki).

**Przykład:** $N=4$, $A_1=9$ $\Rightarrow$ `4`.

## Pomysł i algorytm

Każdej wartości przypisujemy maskę bitową jej dzielników pierwszych ($\le100$; 25 liczb pierwszych). Zgodność to równość masek (zero ma osobny kod, bo dzieli się przez wszystkie). Generujemy tablicę i dla każdego pola porównujemy maski z czterema sąsiadami.

## Krok po kroku (przejście przez kod)

Liczby są zgodne, gdy mają ten sam zbiór dzielników pierwszych. Zbiór
kodujemy maską bitową (0 ma osobny kod -1: dzieli się przez wszystkie liczby pierwsze).

### `kod`

```python
def kod(x):
    if x == 0:
        return -1
    m = 0
    for i, p in enumerate(PIERWSZE):
        if x % p == 0:
            m |= 1 << i
    return m
```


### `rozwiazanie`

```python
def rozwiazanie(n, a1):
    kody = {}
    t = []
    a = a1
    for _ in range(n * n):
        t.append(kody.setdefault(a, kod(a)))
        a = (3 * a) % 53
    wynik = 0
    for i in range(n):
        for j in range(n):
            c = t[i * n + j]
            if ((j > 0 and t[i * n + j - 1] == c) or (j < n - 1 and t[i * n + j + 1] == c)
                    or (i > 0 and t[(i - 1) * n + j] == c) or (i < n - 1 and t[(i + 1) * n + j] == c)):
                wynik += 1
    return wynik
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Czas i pamięć $O(N^2)$.

## Przykład

Wejście:
```
4
9
```
Wyjście:
```
4
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
