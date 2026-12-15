# Zadanie 4: Rurociąg
*Etap III, 2022/23*

## Treść

Z $N\le40$ rur o długościach $L_i\in[1,50]$ zbudować rurociąg o długości $S$, używając minimalnej liczby rur (każdej co najwyżej raz). Brak: `BRAK`.

**Przykład:** `2 7 4 3 11`, $S=16\Rightarrow$ `3`.

## Pomysł i algorytm

Plecak: $dp[s]$ – minimalna liczba rur o sumie $s$; dla każdej rury $L$ i $s$ malejąco: $dp[s]=\min(dp[s],dp[s-L]+1)$. Gdy $S$ przekracza sumę wszystkich długości lub $dp[S]=\infty$, wynik to `BRAK`.

## Krok po kroku (przejście przez kod)

Minimalna liczba rur o sumie długości S: DP typu plecak,
dp[s] = min liczba rur dająca sumę s (każdą rurę użyć co najwyżej raz).

### `rozwiazanie`

```python
def rozwiazanie(rury, s):
    suma = sum(rury)
    if s > suma:
        return None
    INF = float("inf")
    dp = [INF] * (s + 1)
    dp[0] = 0
    for l in rury:
        for x in range(s, l - 1, -1):
            if dp[x - l] + 1 < dp[x]:
                dp[x] = dp[x - l] + 1
    return None if dp[s] == INF else dp[s]
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N\cdot S)$.

## Przykład

Wejście:
```
5
2 7 4 3 11
16
```
Wyjście:
```
3
```

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
