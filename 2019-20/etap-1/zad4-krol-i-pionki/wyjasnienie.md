# Zadanie 4: Król i pionki
*Etap I, 2019/20*

## 1. Treść

Na szachownicy $N\times N$ ($N<500$) stoi $M<50$ białych pionków. Czarny król z $(0,0)$ ma dotrzeć do $(N-1,N-1)$, bijąc po drodze wszystkie pionki. Wyznaczyć minimalną liczbę ruchów króla.

## 2. Przykład

Wejście:
```
8
10
0 3
2 1
3 7
4 0
4 2
4 6
7 2
7 3
6 7
5 5
```
Wyjście:
```
21
```

## 3. Intuicja

Król porusza się o odległość Czebyszewa; trasa start→wszystkie pionki→cel to problem komiwojażera.

## 4. Algorytm

Odległość króla między polami to odległość Czebyszewa $\max(|\Delta r|,|\Delta c|)$. Zadanie to problem komiwojażera (najkrótsza trasa start $\to$ wszystkie pionki $\to$ cel). Dla małego $M$ (Python $\le13$, C++ $\le18$) stosujemy dokładny algorytm Helda–Karpa: $dp[mask][i]$ – minimalna długość trasy odwiedzającej zbiór $mask$ i kończącej się w pionku $i$. Dla większego $M$ używamy heurystyki (najbliższy sąsiad + 2-opt), która **nie gwarantuje** optimum, bo problem jest NP-trudny.

## 5. Dlaczego to działa

dp[mask][i] to minimalna długość trasy odwiedzającej zbiór mask i kończącej w pionku i; przejścia wyczerpują wszystkie kolejności.

## 6. Przykład krok po kroku

Dla jednego pionka (1,3) na planszy 4×4: (0,0)→(1,3) to 3 ruchy, (1,3)→(3,3) to 2 ruchy, razem 5.

## 7. Kod krok po kroku

Król porusza się o 1 pole w 8 kierunkach: odległość = max(|dr|,|dc|).
Szukamy najkrótszej drogi (0,0) -> pionki w dowolnej kolejności -> (N-1,N-1),
czyli wariantu TSP. Dla M <= 13 dokładnie (Held-Karp, bitmaski).
Dla większego M heurystyka (najbliższy sąsiad + 2-opt): wynik może być
nieoptymalny, bo problem jest NP-trudny.

### `odl`

```python
def odl(a, b):
    return max(abs(a[0] - b[0]), abs(a[1] - b[1]))
```

### `dokladnie`

```python
def dokladnie(start, koniec, p):
    m = len(p)
    if m == 0:
        return odl(start, koniec)
    NIESK = float("inf")
    dp = [[NIESK] * m for _ in range(1 << m)]
    for i in range(m):
        dp[1 << i][i] = odl(start, p[i])
    for maska in range(1 << m):
        for i in range(m):
            v = dp[maska][i]
            if v == NIESK:
                continue
            for j in range(m):
                if not maska >> j & 1:
                    nm = maska | 1 << j
                    nv = v + odl(p[i], p[j])
                    if nv < dp[nm][j]:
                        dp[nm][j] = nv
    pelna = (1 << m) - 1
    return min(dp[pelna][i] + odl(p[i], koniec) for i in range(m))
```

### `heurystyka`

```python
def heurystyka(start, koniec, p):
    reszta = p[:]
    trasa = [start]
    while reszta:
        nast = min(reszta, key=lambda x: odl(trasa[-1], x))
        reszta.remove(nast)
        trasa.append(nast)
    trasa.append(koniec)
    poprawa = True
    while poprawa:  # 2-opt z ustalonymi końcami
        poprawa = False
        for i in range(1, len(trasa) - 1):
            for j in range(i + 1, len(trasa) - 1):
                przed = odl(trasa[i - 1], trasa[i]) + odl(trasa[j], trasa[j + 1])
                po = odl(trasa[i - 1], trasa[j]) + odl(trasa[i], trasa[j + 1])
                if po < przed:
                    trasa[i:j + 1] = trasa[i:j + 1][::-1]
                    poprawa = True
    return sum(odl(trasa[i], trasa[i + 1]) for i in range(len(trasa) - 1))
```

### `rozwiazanie`

```python
def rozwiazanie(n, pionki):
    p = list({tuple(x) for x in pionki})
    start, koniec = (0, 0), (n - 1, n - 1)
    if len(p) <= LIMIT_DOKLADNY:
        return dokladnie(start, koniec, p)
    return heurystyka(start, koniec, p)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(2^M\cdot M^2)$ | $O(2^M\cdot M)$ |
| Podejście naiwne (wszystkie permutacje odwiedzin pionków) | $O(M!)$ | – |

**Dlaczego tak:** Held–Karp: 2^M·M stanów, każdy z M przejść. Pamięć: tablica dp[mask][i].

Zmienna *n*: M – liczba pionków.

Dla n = 18 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 4,7·10⁶ operacji, a podejście naiwne (wszystkie permutacje odwiedzin pionków) – ≈ 6,4·10¹⁵.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Dla M>13/18 używana jest heurystyka (nie gwarantuje optimum).

## 10. Uwagi

Dokładny algorytm Helda–Karpa dla małego M (Python ≤ 13, C++ ≤ 18), dla większego — heurystyka.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
