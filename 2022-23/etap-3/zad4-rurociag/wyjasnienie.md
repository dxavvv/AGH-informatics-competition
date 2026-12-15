# Zadanie 4: Rurociąg
*Etap III, 2022/23*

## 1. Treść

Z $N\le40$ rur o długościach $L_i\in[1,50]$ zbudować rurociąg o długości $S$, używając minimalnej liczby rur (każdej co najwyżej raz). Brak: `BRAK`.

**Przykład:** `2 7 4 3 11`, $S=16\Rightarrow$ `3`.

## 2. Przykład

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

## 3. Intuicja

dp[s]=minimalna liczba rur dających sumę s (każda najwyżej raz).

## 4. Algorytm

Plecak: $dp[s]$ – minimalna liczba rur o sumie $s$; dla każdej rury $L$ i $s$ malejąco: $dp[s]=\min(dp[s],dp[s-L]+1)$. Gdy $S$ przekracza sumę wszystkich długości lub $dp[S]=\infty$, wynik to `BRAK`.

## 5. Dlaczego to działa

Iteracja po s malejąco zapewnia jednokrotne użycie rury.

## 6. Przykład krok po kroku

Rury 2,7,4,3,11, S=16: 2+3+11 ⇒ 3 rury.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N\cdot S)$ | $O(S)$ |
| Podejście naiwne (wszystkie podzbiory rur) | $O(2^N)$ | – |

**Dlaczego tak:** Plecak: N rur × S pozycji. Pamięć: jedna tablica długości S+1.

Zmienna *n*: N – liczba rur (S≤2000).

Dla n = 40 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,6·10³ operacji, a podejście naiwne (wszystkie podzbiory rur) – ≈ 1,1·10¹².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

S większe od sumy wszystkich rur ⇒ BRAK.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
