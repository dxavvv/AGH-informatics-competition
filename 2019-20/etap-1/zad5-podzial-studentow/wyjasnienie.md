# Zadanie 5: Podział studentów
*Etap I, 2019/20*

## 1. Treść

Podzielić $N\le300$ studentów na dwie równoliczne grupy o równych sumach punktów ($0\le W\le200$). Odpowiedź `TAK`/`NIE`.

## 2. Przykład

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

## 3. Intuicja

Szukamy podzbioru N/2 elementów o sumie S/2 – to plecak z dodatkowym ograniczeniem na liczbę elementów.

## 4. Algorytm

Konieczne: $N$ parzyste i suma $S$ parzysta. Szukamy podzbioru $N/2$ elementów o sumie $S/2$. DP: $dp[k]$ – bitset osiągalnych sum przy użyciu dokładnie $k$ elementów; dla każdego $x$ i $k$ malejąco: $dp[k+1]\mathrel{|}=dp[k]\ll x$. Odpowiedź: bit $S/2$ w $dp[N/2]$.

## 5. Dlaczego to działa

dp[k] to zbiór osiągalnych sum dokładnie k elementami; aktualizacja malejąco po k zapobiega ponownemu użyciu elementu.

## 6. Przykład krok po kroku

Wagi (1,2,3,4): S=10, szukamy 2 elementów o sumie 5: (1,4) ⇒ TAK.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2\cdot S/64)$ | $O(N\cdot S/64)$ |
| Podejście naiwne (wszystkie podzbiory N/2 elementów) | $O\!\left(\binom{N}{N/2}\right)$ | – |

**Dlaczego tak:** Dla każdego z N elementów i każdego k≤N/2 jedna operacja na bitsecie o długości S≈N·200 (przesunięcie + OR). Pamięć: N/2 bitsetów długości S.

Zmienna *n*: N – liczba studentów.

Dla n = 300 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 2,7·10⁷ operacji, a podejście naiwne (wszystkie podzbiory N/2 elementów) – ≈ 2,0·10⁹⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

N nieparzyste lub S nieparzysta ⇒ NIE od razu.

## Pliki

- [`zad5.py`](zad5.py) – Python
- [`zad5.cpp`](zad5.cpp) – C++17
- [`zad5.ipynb`](zad5.ipynb) – notebook
- [`zad5.pdf`](zad5.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
