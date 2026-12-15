# Zadanie 4: Labirynt
*Etap I, 2022/23*

## Treść

W labiryncie $N\times N$ ($3\le N\le20$) idziemy z $(0,0)$ do $(N-1,N-1)$, tylko w górę, w prawo i w dół, bez powrotu do odwiedzonych komnat. Maksymalizujemy liczbę odwiedzonych komnat (bez startowej). Gdy brak drogi: `BRAK`.

## Pomysł i algorytm

Brak ruchu w lewo i zakaz powrotów oznaczają, że w każdej kolumnie przechodzimy jeden ciągły odcinek pionowy (w górę albo w dół), a potem robimy krok w prawo. DP po kolumnach: $f[r]$ – maksymalna liczba ruchów, by wejść do kolumny $c$ w wierszu $r$. Z $r$ przechodzimy do $r_2$ po wolnych polach (koszt $|r-r_2|$) i wchodzimy w prawo (+1). W ostatniej kolumnie kończymy w wierszu $N-1$.

## Krok po kroku (przejście przez kod)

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

**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N^3)$.

## Przykład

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

## Pliki

- [`zad4.py`](zad4.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad4.cpp`](zad4.cpp) — rozwiązanie w C++17
- [`zad4.ipynb`](zad4.ipynb) — notebook z objaśnieniem krok po kroku
