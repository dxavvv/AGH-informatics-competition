# Zadanie 4: Prostokąty
*Etap III, 2023/24*

## 1. Treść

Prostokąt to $(a,b,h,w)$: podstawa $[a,b]$, wysokość $h$, koszt malowania $w$. Wybrać prostokąty o maksymalnej łącznej powierzchni, tak aby się nie zachodziły (styk w punkcie dozwolony) i łączny koszt był $\le K$. Wypisać liczbę i numery (od 0) wybranych.

## 2. Przykład

Wejście:
```
4 7
2 6 8 2
4 8 9 5
8 9 9 2
10 15 3 1
```
Wyjście:
```
3
0
2
3
```

## 3. Intuicja

To ważone planowanie przedziałów z dodatkowym ograniczeniem kosztu (plecak 0/1).

## 4. Algorytm

Sortujemy prostokąty po końcu $b$. $dp[i][c]$ – maksymalna powierzchnia z pierwszych $i$ prostokątów przy koszcie $\le c$: $dp[i][c]=\max(dp[i-1][c],\ P_i+dp[p(i)][c-w_i])$, gdzie $P_i=(b_i-a_i)h_i$, a $p(i)$ – liczba prostokątów kończących się nie później niż $a_i$ (znajdowana wyszukiwaniem binarnym). Koszt ograniczamy do $\min(K,\sum w)$. Wybór odtwarzamy wsteczne po tabeli.

## 5. Dlaczego to działa

Sortowanie po końcu b, p(i)=ostatni prostokąt kończący się nie później niż a_i; dp bierze albo nie bierze i-ty.

## 6. Przykład krok po kroku

Przykład z PDF: wybrane prostokąty 0, 2 i 3.

## 7. Kod krok po kroku

Wybieramy prostokąty o maksymalnej łącznej powierzchni (b-a)*h tak, by
przedziały [a,b] nie zachodziły na siebie (styk w punkcie dozwolony), a
łączny koszt <= K. DP: prostokąty posortowane po końcu b;
dp[i][c] = max(dp[i-1][c], pole_i + dp[p(i)][c - w_i]), gdzie p(i) =
liczba prostokątów kończących się nie później niż a_i.

### `rozwiazanie`

```python
def rozwiazanie(k, prost):
    n = len(prost)
    kolejnosc = sorted(range(n), key=lambda i: prost[i][1])
    r = [prost[i] for i in kolejnosc]
    konce = [x[1] for x in r]
    c_max = min(k, sum(x[3] for x in r))
    dp = [array("q", [0]) * (c_max + 1)]
    poprz = [0] * (n + 1)
    for i, (a, b, h, w) in enumerate(r, start=1):
        p = bisect_right(konce, a, 0, i - 1)
        poprz[i] = p
        pole = (b - a) * h
        wiersz = dp[i - 1][:]
        if w <= c_max:
            wiersz[w:] = array("q", [max(x, y + pole) for x, y in
                                     zip(dp[i - 1][w:], dp[p][:c_max + 1 - w])])
        dp.append(wiersz)
    wybrane = []
    i, c = n, c_max
    while i > 0:
        if dp[i][c] == dp[i - 1][c]:
            i -= 1
        else:
            wybrane.append(kolejnosc[i - 1])
            c -= r[i - 1][3]
            i = poprz[i]
    return sorted(wybrane)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N\cdot\min(K,\sum w))$ | $O(N\cdot\min(K,\sum w))$ |
| Podejście naiwne (wszystkie podzbiory prostokątów) | $O(2^N)$ | – |

**Dlaczego tak:** Tabela dp[i][c], i≤N, c≤K′. Przejście O(1) + wyszukiwanie binarne p(i). Pamięć O(N·K′) – potrzebna do odtworzenia wyboru.

Zmienna *n*: N – liczba prostokątów.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁴ operacji, a podejście naiwne (wszystkie podzbiory prostokątów) – ≈ 1,3·10³⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Styk w punkcie dozwolony; odtworzenie wyboru wstecz po tabeli.

## 10. Uwagi

Przedziały mogą się stykać (wspólny koniec jest dozwolony).

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
