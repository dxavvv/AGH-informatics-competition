# Zadanie 1: Kwadrat magiczny
*Etap III, 2025/26*

## 1. Treść

Dany jest uszkodzony kwadrat magiczny $N\times N$ ($3\le N\le100$): ktoś zamienił miejscami wartości dwóch pól. Wypisać sumę współrzędnych (wiersz i kolumna, od 0) obu zamienionych pól.

## 2. Przykład

Wejście:
```
4
55 13 19 46
22 40 37 31
34 28 25 43
16 49 52 10
```
Wyjście:
```
5
```

## 3. Intuicja

Zamienione pola leżą na liniach o złej sumie; tylko O(N) pól może być kandydatem.

## 4. Algorytm

Zamiana nie zmienia sumy wszystkich liczb, więc suma magiczna to $S=\text{suma}/N$. Liczymy sumy wierszy, kolumn i obu przekątnych; „złe” linie to te z sumą $\ne S$. Każde zamienione pole leży na złej linii, więc kandydatów jest $O(N)$. Dla pary kandydatów o wartościach $u\ne v$ aktualizujemy sumy dotkniętych linii o $\pm(v-u)$ i sprawdzamy w $O(1)$, czy wszystkie złe linie są naprawione, a dotknięte linie mają sumę $S$.

## 5. Dlaczego to działa

Po zamianie dwóch pól sumy tylko 2–4 linii się zmieniają, więc po zamianie próbnej sprawdzamy w O(1), czy wszystkie linie wracają do S.

## 6. Przykład krok po kroku

Przykład z PDF: zamienione 19 (3,0) i 16 (0,2) ⇒ 3+0+0+2=5.

## 7. Kod krok po kroku

Ktoś zamienił miejscami dwa pola poprawnego kwadratu magicznego. Wypisujemy
sumę współrzędnych (wiersz+kolumna, indeksy od 0) obu zamienionych pól.
Suma magiczna S = suma wszystkich / N. Kandydaci to pola leżące na liniach
(wiersz/kolumna/przekątna) o złej sumie; parę sprawdzamy w O(1).

### `rozwiazanie`

```python
def rozwiazanie(a):
    n = len(a)
    s = sum(map(sum, a)) // n
    # linie: wiersze 0..n-1, kolumny n..2n-1, przekątne 2n (główna) i 2n+1
    sumy = [0] * (2 * n + 2)
    for i in range(n):
        for j in range(n):
            sumy[i] += a[i][j]
            sumy[n + j] += a[i][j]
            if i == j:
                sumy[2 * n] += a[i][j]
            if i + j == n - 1:
                sumy[2 * n + 1] += a[i][j]

    def linie(r, c):
        l = [r, n + c]
        if r == c:
            l.append(2 * n)
        if r + c == n - 1:
            l.append(2 * n + 1)
        return l

    zle = {i for i, v in enumerate(sumy) if v != s}
    if not zle:
        return 0
    kandydaci = [(r, c) for r in range(n) for c in range(n)
                 if any(l in zle for l in linie(r, c))]
    for x in range(len(kandydaci)):
        r1, c1 = kandydaci[x]
        for y in range(x + 1, len(kandydaci)):
            r2, c2 = kandydaci[y]
            delta = a[r2][c2] - a[r1][c1]
            if delta == 0:
                continue
            zmiany = {}
            for l in linie(r1, c1):
                zmiany[l] = zmiany.get(l, 0) + delta
            for l in linie(r2, c2):
                zmiany[l] = zmiany.get(l, 0) - delta
            if zle <= zmiany.keys() and all(sumy[l] + d == s for l, d in zmiany.items()):
                return r1 + c1 + r2 + c2
    return -1
```

1. linie: wiersze 0..n-1, kolumny n..2n-1, przekątne 2n (główna) i 2n+1

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2)$ | $O(N^2)$ |
| Podejście naiwne (sprawdzanie wszystkich par pól po zamianie) | $O(N^6)$ | – |

**Dlaczego tak:** Sumy linii O(N²); kandydatów O(N), par O(N²), każda sprawdzana w O(1). Pamięć: macierz.

Zmienna *n*: N – bok kwadratu.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁴ operacji, a podejście naiwne (sprawdzanie wszystkich par pól po zamianie) – ≈ 1,0·10⁶.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Pola na wspólnej linii; przekątne jako dodatkowe linie.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
