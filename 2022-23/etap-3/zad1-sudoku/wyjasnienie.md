# Zadanie 1: Sudoku
*Etap III, 2022/23*

## Treść

W poprawnym sudoku $9\times9$ zamieniono miejscami dwa małe kwadraty $3\times3$ (numerowane wierszami 1–9). Wskazać numery zamienionych kwadratów rosnąco.

## Pomysł i algorytm

Par kwadratów jest $\binom92=36$. Dla każdej zamieniamy kwadraty i sprawdzamy poprawność sudoku (w każdym wierszu, kolumnie i kwadracie cyfry 1–9, maski bitowe); pierwsza poprawna para jest odpowiedzią.

## Krok po kroku (przejście przez kod)

W poprawnym sudoku zamieniono dwa małe kwadraty 3x3 (numerowane wierszami
1..9). Próbujemy wszystkie 36 par; poprawne sudoku po zamianie wskazuje parę.

### `poprawne`

```python
def poprawne(t):
    cel = set(range(1, 10))
    for i in range(9):
        if set(t[i]) != cel or {t[r][i] for r in range(9)} != cel:
            return False
    for br in range(0, 9, 3):
        for bc in range(0, 9, 3):
            if {t[br + i][bc + j] for i in range(3) for j in range(3)} != cel:
                return False
    return True
```


### `zamien`

```python
def zamien(t, a, b):
    s = [w[:] for w in t]
    ra, ca = divmod(a, 3)
    rb, cb = divmod(b, 3)
    for i in range(3):
        for j in range(3):
            s[3 * ra + i][3 * ca + j], s[3 * rb + i][3 * cb + j] = \
                t[3 * rb + i][3 * cb + j], t[3 * ra + i][3 * ca + j]
    return s
```


### `rozwiazanie`

```python
def rozwiazanie(t):
    for a, b in combinations(range(9), 2):
        if poprawne(zamien(t, a, b)):
            return a + 1, b + 1
    return None
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$36\cdot O(81)$.

## Przykład

Wejście:
```
8 1 2 7 5 3 6 4 9
9 4 3 6 8 2 1 7 5
6 7 5 4 9 1 2 8 3
1 5 4 3 6 8 8 9 6
3 6 9 9 1 7 7 2 1
2 8 7 4 5 2 5 3 4
5 2 1 9 7 4 2 3 7
4 3 8 5 2 6 8 4 5
7 9 6 3 1 8 1 6 9
```
Wyjście:
```
5 9
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
