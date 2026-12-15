# Zadanie 4: Działki
*Etap I, 2023/24*

## Treść

Działki $1..N$ ($3\le N\le100$) mają ceny $C_i$. Sprzedane nie mogą być sąsiednie działki. Wyznaczyć maksymalny zysk.

**Przykład:** `12 8 4 13 5 9 2 8` $\Rightarrow$ `42`.

## Pomysł i algorytm

DP po działkach: `bierz` – najlepszy zysk, gdy ostatnia działka jest sprzedana, `pomin` – gdy nie. Przejście: $\text{bierz}=text{pomin}+C_i$,

## Krok po kroku (przejście przez kod)

Maksymalna suma cen działek bez sąsiadujących (klasyczne DP).

### `rozwiazanie`

```python
def rozwiazanie(c):
    bierz, pomin = 0, 0  # najlepszy zysk z / bez ostatniej działki
    for x in c:
        bierz, pomin = pomin + x, max(bierz, pomin)
    return max(bierz, pomin)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$text{pomin}=\max(\text{bierz},\text{pomin})$.

## Przykład

Wejście:
```
8
12
8
4
13
5
9
2
8
```
Wyjście:
```
42
```

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
