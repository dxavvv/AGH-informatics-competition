# Zadanie 5: Podział studentów
*Etap I, 2019/20*

## Treść

Podzielić $N\le300$ studentów na dwie równoliczne grupy o równych sumach punktów ($0\le W\le200$). Odpowiedź `TAK`/`NIE`.

## Pomysł i algorytm

Konieczne: $N$ parzyste i suma $S$ parzysta. Szukamy podzbioru $N/2$ elementów o sumie $S/2$. DP: $dp[k]$ – bitset osiągalnych sum przy użyciu dokładnie $k$ elementów; dla każdego $x$ i $k$ malejąco: $dp[k+1]\mathrel{|}=dp[k]\ll x$. Odpowiedź: bit $S/2$ w $dp[N/2]$.

## Krok po kroku (przejście przez kod)

Czy da się podzielić N studentów na dwie równoliczne grupy o równych sumach?
Potrzebny podzbiór N/2 elementów o sumie S/2. DP po liczbie elementów:
dp[k] = bitmaska osiągalnych sum przy użyciu k elementów.

### `rozwiazanie`

```python
def rozwiazanie(w):
    n, s = len(w), sum(w)
    if n % 2 or s % 2:
        return False
    k = n // 2
    dp = [0] * (k + 1)
    dp[0] = 1
    for x in w:
        for j in range(min(k - 1, n), -1, -1):
            dp[j + 1] |= dp[j] << x
    return bool(dp[k] >> (s // 2) & 1)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N\cdot N/2\cdot S/64)$ (bitsety).

## Przykład

Wejście:
```
10
70
150
80
120
200
50
190
55
60
65
```
Wyjście:
```
TAK
```

## Pliki

- [`zad5.py`](zad5.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad5.cpp`](zad5.cpp) — rozwiązanie w C++17
- [`zad5.ipynb`](zad5.ipynb) — notebook z objaśnieniem krok po kroku
