# Zadanie 1: Macierz
*Etap I, 2020/21*

## 1. Treść

Macierz $N\times N$ ($N\le1000$) i $M$ operacji: `A S` – obrót o $S$ stopni (wielokrotność $90^\circ$, w prawo), `Q R C` – wartość pola, `U R C V` – zmiana pola *macierzy początkowej* na $V$ (poprzednie obroty obowiązują już na zaktualizowanej macierzy).

## 2. Przykład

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

## 3. Intuicja

Nie obracamy – śledzimy sumaryczny obrót modulo 4 i przeliczamy współrzędne zapytania.

## 4. Algorytm

Nie obracamy macierzy. Utrzymujemy $k=\sum S/90 \bmod 4$. Zapytanie $(r,c)$ po $k$ obrotach w prawo odpowiada polu macierzy początkowej, które otrzymujemy $k$-krotnie stosując $(r,c)\mapsto(N-1-c,\,r)$ (bo po jednym obrocie $nowa[r][c]=stara[N-1-c][r]$). Aktualizacja zmienia bezpośrednio element macierzy początkowej.

## 5. Dlaczego to działa

Po jednym obrocie w prawo nowa[r][c]=stara[N−1−c][r]; k obrotów to k-krotne złożenie tego przekształcenia.

## 6. Przykład krok po kroku

Dla N=3, k=1: pole (0,0) w obróconej macierzy to stara[2][0] (lewy dolny róg).

## 7. Kod krok po kroku

Nie obracamy macierzy fizycznie: pamiętamy łączną liczbę obrotów o 90 stopni
(w prawo) mod 4. Zapytanie (R,C) tłumaczymy na współrzędne w macierzy
początkowej; aktualizacje dotyczą współrzędnych macierzy początkowej.

### `oryginalne` – Współrzędne w macierzy początkowej dla pola (r,c) po k obrotach w prawo.

```python
def oryginalne(r, c, k, n):
    """Współrzędne w macierzy początkowej dla pola (r,c) po k obrotach w prawo."""
    for _ in range(k):
        # po jednym obrocie: nowa[r][c] = stara[n-1-c][r]
        r, c = n - 1 - c, r
    return r, c
```

1. po jednym obrocie: nowa[r][c] = stara[n-1-c][r]

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2+M)$ | $O(N^2)$ |
| Podejście naiwne (fizyczne obracanie macierzy przy każdej operacji A) | $O(M\cdot N^2)$ | – |

**Dlaczego tak:** Wczytanie macierzy O(N²); każde zapytanie, obrót i aktualizacja to O(1). Pamięć: macierz.

Zmienna *n*: N – bok macierzy.

Dla n = 1000 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (fizyczne obracanie macierzy przy każdej operacji A) – ≈ 1,0·10⁹.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Obroty o wielokrotności 90°; aktualizacje dotyczą macierzy początkowej.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
