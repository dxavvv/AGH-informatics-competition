# Zadanie 3: Uncrossed lines
*Etap I, 2024/25*

## Treść

Dane są tablice $T_1,T_2$ ($n_1,n_2\le500$). Łączymy odcinkami równe liczby $T_1[i]=T_2[j]$ tak, by odcinki się nie przecinały i nie dzieliły końców. Wyznaczyć największą liczbę odcinków.

**Przykład:** `1 3 7 1 7 5` i `1 9 2 5 1` $\Rightarrow$ `2`.

## Pomysł i algorytm

Nieprzecinające się odcinki zachowują kolejność w obu tablicach, więc zadanie to najdłuższy wspólny podciąg (LCS):
$dp[i][j]=dp[i-1][j-1]+1$ gdy $T_1[i]=T_2[j]$, w przeciwnym razie $\max(dp[i-1][j],dp[i][j-1])$.

## Krok po kroku (przejście przez kod)

Maksymalna liczba nieprzecinających się odcinków = długość najdłuższego
wspólnego podciągu (LCS), programowanie dynamiczne.

### `rozwiazanie`

```python
def rozwiazanie(a, b):
    dp = [0] * (len(b) + 1)  # dp[j] = LCS prefiksu a (dotąd) i b[:j]
    for x in a:
        poprz = 0  # dp[i-1][j-1]
        for j in range(1, len(b) + 1):
            tmp = dp[j]
            dp[j] = poprz + 1 if x == b[j - 1] else max(dp[j], dp[j - 1])
            poprz = tmp
    return dp[len(b)]
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Czas $O(n_1n_2)$.

## Przykład

Wejście:
```
6 5
1 3 7 1 7 5
1 9 2 5 1
```
Wyjście:
```
2
```

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
