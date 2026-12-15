# Zadanie 4: Labirynt
*Etap I, 2022/23*

## 1. Treść

W labiryncie $N\times N$ ($3\le N\le20$) idziemy z $(0,0)$ do $(N-1,N-1)$, tylko w górę, w prawo i w dół, bez powrotu do odwiedzonych komnat. Maksymalizujemy liczbę odwiedzonych komnat (bez startowej). Gdy brak drogi: `BRAK`.

## 2. Przykład

Wejście:
```
4
....
..#.
..#.
....
```
Wyjście:
```
12
```

## 3. Intuicja

Bez ruchu w lewo i bez powrotów w każdej kolumnie przechodzimy jeden ciągły odcinek pionowy, potem krok w prawo.

## 4. Algorytm

Brak ruchu w lewo i zakaz powrotów oznaczają, że w każdej kolumnie przechodzimy jeden ciągły odcinek pionowy (w górę albo w dół), a potem robimy krok w prawo. DP po kolumnach: $f[r]$ – maksymalna liczba ruchów, by wejść do kolumny $c$ w wierszu $r$. Z $r$ przechodzimy do $r_2$ po wolnych polach (koszt $|r-r_2|$) i wchodzimy w prawo (+1). W ostatniej kolumnie kończymy w wierszu $N-1$.

## 5. Dlaczego to działa

Wystarczy f[r] = maksimum ruchów do wejścia w kolumnę c w wierszu r; odcinek pionowy po wolnych polach jest jednoznaczny.

## 6. Przykład krok po kroku

Labirynt 4×4 z przeszkodami w środku: optymalna trasa DDDPGGGPPDDD odwiedza 12 komnat.

## 7. Kod krok po kroku

Z (0,0) do (n-1,n-1), ruchy tylko Góra/Prawo/Dół, bez powrotu na odwiedzone
komnaty. Maksymalizujemy liczbę odwiedzonych komnat (bez startowej).
W każdej kolumnie przechodzimy ciągły pionowy odcinek, potem idziemy w prawo.

### `rozwiazanie`

```python
def rozwiazanie(plan):
    n = len(plan)
    wolne = lambda r, c: plan[r][c] == "."
    # f[r] = maks. liczba ruchów, by wejść do kolumny c w wierszu r
    f = [MINUS] * n
    f[0] = 0
    for c in range(n):
        g = [MINUS] * n
        for r in range(n):
            if f[r] == MINUS or not wolne(r, c):
                continue
            # pionowy przejazd z r do r2 po wolnych polach
            for kierunek in (1, -1):
                r2 = r
                while 0 <= r2 < n and wolne(r2, c):
                    koszt = f[r] + abs(r2 - r)
                    if c == n - 1:
                        if r2 == n - 1:
                            g[r2] = max(g[r2], koszt)
                    elif wolne(r2, c + 1):
                        g[r2] = max(g[r2], koszt + 1)  # +1: wejście w prawo
                    r2 += kierunek
        f = g
    return f[n - 1]
```

1. f[r] = maks. liczba ruchów, by wejść do kolumny c w wierszu r
2. pionowy przejazd z r do r2 po wolnych polach

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^3)$ | $O(N)$ |
| Podejście naiwne (DFS po wszystkich ścieżkach) | $O(3^{N^2})$ | – |

**Dlaczego tak:** N kolumn × N wierszy × N wierszy docelowych w kolumnie. Pamięć: tablica f długości N.

Zmienna *n*: N – bok labiryntu.

Dla n = 20 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 8,0·10³ operacji, a podejście naiwne (DFS po wszystkich ścieżkach) – ≈ 2,6·10¹²⁰ (liczone dla n = 400 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Brak drogi ⇒ BRAK; startowej nie liczymy.

## Pliki

- [`zad4.py`](zad4.py) – Python
- [`zad4.cpp`](zad4.cpp) – C++17
- [`zad4.ipynb`](zad4.ipynb) – notebook
- [`zad4.pdf`](zad4.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
