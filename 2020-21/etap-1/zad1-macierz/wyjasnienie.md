# Zadanie 1: Macierz
*Etap I, 2020/21*

## Treść

Macierz $N\times N$ ($N\le1000$) i $M$ operacji: `A S` – obrót o $S$ stopni (wielokrotność $90^\circ$, w prawo), `Q R C` – wartość pola, `U R C V` – zmiana pola *macierzy początkowej* na $V$ (poprzednie obroty obowiązują już na zaktualizowanej macierzy).

## Pomysł i algorytm

Nie obracamy macierzy. Utrzymujemy $k=\sum S/90 \bmod 4$. Zapytanie $(r,c)$ po $k$ obrotach w prawo odpowiada polu macierzy początkowej, które otrzymujemy $k$-krotnie stosując $(r,c)\mapsto(N-1-c,\,r)$ (bo po jednym obrocie $nowa[r][c]=stara[N-1-c][r]$). Aktualizacja zmienia bezpośrednio element macierzy początkowej.

## Krok po kroku (przejście przez kod)

Nie obracamy macierzy fizycznie: pamiętamy łączną liczbę obrotów o 90 stopni
(w prawo) mod 4. Zapytanie (R,C) tłumaczymy na współrzędne w macierzy
początkowej; aktualizacje dotyczą współrzędnych macierzy początkowej.

### `oryginalne` — Współrzędne w macierzy początkowej dla pola (r,c) po k obrotach w prawo.

```python
def oryginalne(r, c, k, n):
    """Współrzędne w macierzy początkowej dla pola (r,c) po k obrotach w prawo."""
    for _ in range(k):
        # po jednym obrocie: nowa[r][c] = stara[n-1-c][r]
        r, c = n - 1 - c, r
    return r, c
```

1. po jednym obrocie: nowa[r][c] = stara[n-1-c][r]

**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Wczytanie $O(N^2)$, każda operacja $O(1)$.

## Przykład

Wejście:
```
2 7
1 2
3 4
A 90
Q 0 0
Q 0 1
A 90
Q 0 0
U 0 0 6
Q 1 1
```
Wyjście:
```
3
1
4
6
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
