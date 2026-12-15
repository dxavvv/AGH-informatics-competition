# Zadanie 4: Król i pionki
*Etap I, 2019/20*

## Treść

Na szachownicy $N\times N$ ($N<500$) stoi $M<50$ białych pionków. Czarny król z $(0,0)$ ma dotrzeć do $(N-1,N-1)$, bijąc po drodze wszystkie pionki. Wyznaczyć minimalną liczbę ruchów króla.

## Pomysł i algorytm

Odległość króla między polami to odległość Czebyszewa $\max(|\Delta r|,|\Delta c|)$. Zadanie to problem komiwojażera (najkrótsza trasa start $\to$ wszystkie pionki $\to$ cel). Dla małego $M$ (Python $\le13$, C++ $\le18$) stosujemy dokładny algorytm Helda–Karpa: $dp[mask][i]$ – minimalna długość trasy odwiedzającej zbiór $mask$ i kończącej się w pionku $i$. Dla większego $M$ używamy heurystyki (najbliższy sąsiad + 2-opt), która **nie gwarantuje** optimum, bo problem jest NP-trudny.

## Krok po kroku (przejście przez kod)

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


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Dokładnie: $O(2^MM^2)$. Heurystyka: $O(M^2)$ na iterację poprawy.

## Przykład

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

## Uwagi

Dokładny algorytm Helda–Karpa dla małego M (Python ≤ 13, C++ ≤ 18), dla większego — heurystyka.

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
