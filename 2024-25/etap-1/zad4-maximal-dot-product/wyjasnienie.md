# Zadanie 4: Maximal dot product
*Etap I, 2024/25*

## 1. Treść

Dane są tablice `nums1`, `nums2` ($\le500$ elementów, wartości z $[-1000,1000]$). Znaleźć największy iloczyn skalarny niepustych podciągów o tej samej długości.

**Przykłady:** `2 1 -2 5` i `3 0 -6` $\Rightarrow$ `18`; `-1 -1` i `1 1` $\Rightarrow$ `-1`.

## 2. Przykład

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

## 3. Intuicja

To wariant LCS z wagami: parując a_i z b_j zyskujemy a_i·b_j, a poprzednia para może być pominięta (max z 0), bo podciąg ma być niepusty, ale nie musi się rozszerzać wcześniejszym zyskiem.

## 4. Algorytm

DP: $dp[i][j]$ to maksimum dla prefiksów długości $i$ i $j$.
\[dp[i][j]=\max\bigl(dp[i-1][j],\ dp[i][j-1],\ a_ib_j+\max(0,dp[i-1][j-1])\bigr),\]
gdzie wyraz $\max(0,\cdot)$ oznacza, że parę $(a_i,b_j)$ możemy zacząć od nowa (podciąg niepusty). Początkowo $dp=-\infty$. Wynik: $dp[n_1][n_2]$ (może być ujemny).

## 5. Dlaczego to działa

dp[i][j] = maksimum po prefiksach; trzy opcje (pomiń a_i, pomiń b_j, sparuj) wyczerpują wszystkie przypadki. Wartość początkowa −∞ gwarantuje niepusty podciąg.

## 6. Przykład krok po kroku

a=(2,−2), b=(3,−1): sparowanie obu par daje 6+2=8; sama pierwsza para daje 6, więc wynik 8.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(n_1\cdot n_2)$ | $O(n_1\cdot n_2)$ |
| Podejście naiwne (wszystkie pary podciągów równej długości) | $O(4^{n})$ | – |

**Dlaczego tak:** Tabela dp (n₁+1)×(n₂+1), każda komórka O(1). Pamięć: O(n₁n₂), do ścieśnienia do O(n₂).

Zmienna *n*: n₁=n₂ – długości tablic.

Dla n = 500 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 2,5·10⁵ operacji, a podejście naiwne (wszystkie pary podciągów równej długości) – ≈ 1,1·10³⁰¹ (liczone dla n = 1000 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Wszystkie liczby ujemne ⇒ wynik ujemny (najmniej ujemny iloczyn); wynik niepusty.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
