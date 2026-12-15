# Zadanie 4: Kwadrat z największą liczbą punktów
*Etap III, 2018/19*

## 1. Treść

Dane $N\le 10^5$ punktów (współrzędne do $10^6$ co do modułu, powtórzenia dozwolone) i bok $M\le 10^5$. Znaleźć maksymalną liczbę punktów w kwadracie $M\times M$ o bokach równoległych do osi (z brzegiem).

## 2. Przykład

Wejście:
```
10 3
2 3
0 9
3 7
-2 11
-2 6
-3 3
5 11
0 4
5 5
2 9
```
Wyjście:
```
3
```

## 3. Intuicja

Punkt (x,y) leży w kwadracie z dolnym bokiem b ⇔ b∈[y−M,y]; w oknie po x dodajemy +1 na tym przedziale.

## 4. Algorytm

Sortujemy punkty po $x$ i utrzymujemy okno $x_j-x_i\le M$. Punkt $(x,y)$ leży w kwadracie z dolnym bokiem $b$ iff $b\in[y-M,y]$. Po kompresji współrzędnych $y$ dodajemy $+1$ na przedziale w drzewie przedziałowym (dodawanie na przedziale, maksimum globalne); przy wyjściu z okna dodajemy $-1$.

## 5. Dlaczego to działa

Maksimum w drzewie po wszystkich oknach to największa liczba punktów w jakimkolwiek kwadracie.

## 6. Przykład krok po kroku

Przykład z PDF (M=3) daje 3.

## 7. Kod krok po kroku

Kwadrat o boku M (domknięty, osie równoległe). Punkty sortujemy po x i
przesuwamy okno x_j - x_i <= M. Dolny bok kwadratu wystarczy wybierać spośród
y punktów: punkt (x,y) pokrywają kwadraty z dolnym bokiem w [y-M, y] --
dodajemy +1 na tym przedziale (po kompresji y). Drzewo przedziałowe
(dodawanie na przedziale, maksimum globalne) bez propagacji.

### `rozwiazanie`

```python
def rozwiazanie(m, punkty):
    punkty = sorted(punkty)
    ys = sorted({y for _, y in punkty})
    size = 1
    while size < len(ys):
        size *= 2
    mx = [0] * (2 * size)
    d = [0] * (2 * size)

    def zastosuj(p, v):
        mx[p] += v
        if p < size:
            d[p] += v

    def przebuduj(p):
        p >>= 1
        while p:
            mx[p] = max(mx[2 * p], mx[2 * p + 1]) + d[p]
            p >>= 1

    def dodaj(l, r, v):
        l += size
        r += size + 1
        l0, r0 = l, r - 1
        while l < r:
            if l & 1:
                zastosuj(l, v)
                l += 1
            if r & 1:
                r -= 1
                zastosuj(r, v)
            l >>= 1
            r >>= 1
        przebuduj(l0)
        przebuduj(r0)

    zakres = [(bisect_left(ys, y - m), bisect_left(ys, y)) for _, y in punkty]
    wynik = 0
    i = 0
    for j, (x, _) in enumerate(punkty):
        dodaj(*zakres[j], 1)
        while x - punkty[i][0] > m:
            dodaj(*zakres[i], -1)
            i += 1
        wynik = max(wynik, mx[1])
    return wynik
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N\log N)$ | $O(N)$ |
| Podejście naiwne (dla każdej pozycji kwadratu zliczanie punktów) | $O(N^2)$ | – |

**Dlaczego tak:** Sortowanie O(N log N), drzewo przedziałowe O(log N) na punkt. Pamięć O(N).

Zmienna *n*: N – liczba punktów.

Dla n = 10⁵ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,7·10⁶ operacji, a podejście naiwne (dla każdej pozycji kwadratu zliczanie punktów) – ≈ 1,0·10¹⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Duplikaty punktów; współrzędne ujemne.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
