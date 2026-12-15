# Zadanie 3: Podział
*Etap I, 2025/26*

## Treść

Dany jest ciąg $N$ cyfr ($9\le N\le99$). Tniemy go na co najmniej dwa kawałki będące liczbami pierwszymi, w żadnym kawałku cyfry się nie powtarzają. Należy wypisać minimalną liczbę kawałków lub `BRAK`.

**Przykład:** `1374121319` $\Rightarrow$ `5` (137|41|2|13|19).

## Pomysł i algorytm

- Kawałek bez powtórzeń cyfr ma najwyżej 10 cyfr, więc jest to liczba $<10^{10}$.
- DP: $dp[j]=\min_{i<j}(dp[i]+1)$, gdy $s[i..j)$ nie zaczyna się od zera, ma różne cyfry i jest pierwsze. $dp[0]=0$.
- Zakaz pojedynczego kawałka: pomijamy przejście $0\to N$.
- Pierwszość: dzielenie próbne do $\sqrt n$ (C++) lub test Millera–Rabina (Python).

## Krok po kroku (przejście przez kod)

Dzielimy ciąg cyfr na >= 2 kawałki; każdy kawałek to liczba pierwsza
(bez zer wiodących) o niepowtarzających się cyfrach. Minimalizujemy liczbę kawałków.

### `pierwsza` — Deterministyczny test Millera-Rabina dla n < 3,3*10^24.

```python
def pierwsza(n):
    """Deterministyczny test Millera-Rabina dla n < 3,3*10^24."""
    if n < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True
```


### `rozwiazanie`

```python
def rozwiazanie(s):
    n = len(s)
    dp = [NIESK] * (n + 1)  # dp[i] = min kawałków dla prefiksu długości i
    dp[0] = 0
    for i in range(n):
        if dp[i] == NIESK or s[i] == "0":
            continue
        for j in range(i + 1, min(n, i + 10) + 1):
            kawalek = s[i:j]
            if len(set(kawalek)) < len(kawalek):
                break  # dalsze kawałki też mają powtórzenie
            if i == 0 and j == n:
                continue  # co najmniej dwa kawałki
            if pierwsza(int(kawalek)):
                dp[j] = min(dp[j], dp[i] + 1)
    return dp[n]
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N\cdot10)$ testów pierwszości; dzielenie próbne $O(10^5)$ na test.

## Przykład

Wejście:
```
1374121319
```
Wyjście:
```
5
```

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
