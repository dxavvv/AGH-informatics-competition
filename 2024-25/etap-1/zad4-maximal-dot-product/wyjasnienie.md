# Zadanie 4: Maximal dot product
*Etap I, 2024/25*

## Treść

Dane są tablice `nums1`, `nums2` ($\le500$ elementów, wartości z $[-1000,1000]$). Znaleźć największy iloczyn skalarny niepustych podciągów o tej samej długości.

**Przykłady:** `2 1 -2 5` i `3 0 -6` $\Rightarrow$ `18`; `-1 -1` i `1 1` $\Rightarrow$ `-1`.

## Pomysł i algorytm

DP: $dp[i][j]$ to maksimum dla prefiksów długości $i$ i $j$.
\[dp[i][j]=\max\bigl(dp[i-1][j],\ dp[i][j-1],\ a_ib_j+\max(0,dp[i-1][j-1])\bigr),\]
gdzie wyraz $\max(0,\cdot)$ oznacza, że parę $(a_i,b_j)$ możemy zacząć od nowa (podciąg niepusty). Początkowo $dp=-\infty$. Wynik: $dp[n_1][n_2]$ (może być ujemny).

## Krok po kroku (przejście przez kod)

dp[i][j] = maks. iloczyn skalarny niepustych równolicznych podciągów
a[:i] i b[:j]. Para (a_i, b_j) może zaczynać nowy podciąg albo
rozszerzać poprzedni (tylko gdy ten ma dodatni wkład).

### `rozwiazanie`

```python
def rozwiazanie(a, b):
    n, m = len(a), len(b)
    dp = [[MINUS_NIESK] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            iloczyn = a[i - 1] * b[j - 1]
            dp[i][j] = max(dp[i - 1][j], dp[i][j - 1],
                           iloczyn + max(0, dp[i - 1][j - 1]))
    return dp[n][m]
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Czas $O(n_1n_2)$.

## Przykład

Wejście:
```
2 2
-1 -1
1 1
```
Wyjście:
```
-1
```

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
