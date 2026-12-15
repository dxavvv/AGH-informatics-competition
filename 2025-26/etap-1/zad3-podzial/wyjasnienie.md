# Zadanie 3: Podział
*Etap I, 2025/26*

## 1. Treść

Dany jest ciąg $N$ cyfr ($9\le N\le99$). Tniemy go na co najmniej dwa kawałki będące liczbami pierwszymi, w żadnym kawałku cyfry się nie powtarzają. Należy wypisać minimalną liczbę kawałków lub `BRAK`.

**Przykład:** `1374121319` $\Rightarrow$ `5` (137|41|2|13|19).

## 2. Przykład

Wejście:
```
1374121319
```
Wyjście:
```
5
```

## 3. Intuicja

Kawałek bez powtarzających się cyfr ma najwyżej 10 cyfr, więc to liczba <10^10. Można więc kawałki testować na pierwszość i zrobić klasyczne DP „minimalna liczba kawałków prefiksu”.

## 4. Algorytm

- Kawałek bez powtórzeń cyfr ma najwyżej 10 cyfr, więc jest to liczba $<10^{10}$.
- DP: $dp[j]=\min_{i<j}(dp[i]+1)$, gdy $s[i..j)$ nie zaczyna się od zera, ma różne cyfry i jest pierwsze. $dp[0]=0$.
- Zakaz pojedynczego kawałka: pomijamy przejście $0\to N$.
- Pierwszość: dzielenie próbne do $\sqrt n$ (C++) lub test Millera–Rabina (Python).

## 5. Dlaczego to działa

dp[j]=min dp[i]+1 po wszystkich poprawnych kawałkach s[i..j); wykluczenie przejścia 0→N zapewnia co najmniej dwa kawałki.

## 6. Przykład krok po kroku

Dla 1374121319: dp daje podział 137|41|2|13|19 (wszystko liczby pierwsze, w każdym kawałku cyfry różne) – 5 kawałków.

## 7. Kod krok po kroku

Dzielimy ciąg cyfr na >= 2 kawałki; każdy kawałek to liczba pierwsza
(bez zer wiodących) o niepowtarzających się cyfrach. Minimalizujemy liczbę kawałków.

### `pierwsza` – Deterministyczny test Millera-Rabina dla n < 3,3*10^24.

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N\cdot 10\cdot\sqrt{10^{10}})\ \text{lub}\ O(N\cdot 10\cdot\log^2 n)$ | $O(N)$ |
| Podejście naiwne (sprawdzanie wszystkich 2^(N−1) sposobów cięcia) | $O(2^N)$ | – |

**Dlaczego tak:** DP po N pozycjach, z każdej co najwyżej 10 kawałków (bez powtórzeń cyfr kawałek ma ≤10 cyfr), każdy z testem pierwszości (Miller–Rabin w Pythonie: O(log²n)). Pamięć: tablica dp długości N+1.

Zmienna *n*: N – długość ciągu cyfr.

Dla n = 99 (maksymalny rozmiar danych) rozwiązanie wykonuje 99 operacji, a podejście naiwne (sprawdzanie wszystkich 2^(N−1) sposobów cięcia) – ≈ 6,3·10²⁹.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Kawałek z zerem wiodącym jest zabroniony; podział na jeden kawałek jest zabroniony; BRAK, gdy dp[N]=∞.

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
