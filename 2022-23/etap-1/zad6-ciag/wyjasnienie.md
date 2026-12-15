# Zadanie 6: Ciąg
*Etap I, 2022/23*

## Treść

Dany jest ciąg $N$ dodatnich ułamków $L_i/M_i$ ($3\le N\le1000$, $L_i,M_i\le1000$). Wyznaczyć długość najdłuższego spójnego fragmentu (co najmniej 3 elementy) będącego ciągiem geometrycznym, albo `BRAK`.

**Przykład:** `1/10, 1/8, 1/4, 1/2, 3/4, 9/8, 27/16, 1/2` $\Rightarrow$ `4`.

## Pomysł i algorytm

Liczymy ilorazy $q_i=a_{i+1}/a_i$ (dokładnie, jako ułamki lub mnożeniem na krzyż). Fragment długości $k$ ma $k-1$ równych kolejnych ilorazów. Szukamy najdłuższej serii równych ilorazów; jeśli ma co najmniej 2, odpowiedzią jest jej długość $+1$.

## Krok po kroku (przejście przez kod)

Najdłuższy spójny fragment (>= 3 elementy) będący ciągiem geometrycznym
liczb wymiernych. Porównujemy kolejne ilorazy a[i+1]/a[i] (jako ułamki).

### `rozwiazanie`

```python
def rozwiazanie(a):
    n = len(a)
    ilorazy = [a[i + 1] / a[i] for i in range(n - 1)]
    najlepszy = 0
    seria = 1  # liczba kolejnych równych ilorazów
    for i in range(1, len(ilorazy)):
        seria = seria + 1 if ilorazy[i] == ilorazy[i - 1] else 1
        najlepszy = max(najlepszy, seria)
    return najlepszy + 1 if najlepszy >= 2 else None  # fragment: seria + 1 elementów
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N)$.

## Przykład

Wejście:
```
8
1 10 1 8 1 4 1 2 3 4 9 8 27 16 5 10
```
Wyjście:
```
4
```

## Pliki

- [`zad6.py`](zad6.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad6.cpp`](zad6.cpp) — rozwiązanie w C++17
- [`zad6.ipynb`](zad6.ipynb) — notebook z objaśnieniem krok po kroku
