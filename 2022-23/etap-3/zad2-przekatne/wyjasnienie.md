# Zadanie 2: Przekątne
*Etap III, 2022/23*

## Treść

Ciąg: $A_1=A_2=1$, $A_n=(A_{n-2}\bmod10)+A_{n-1}$. Tablicę $N\times N$ ($N\le40$) wypełniamy kolejnymi wyrazami po spirali zgodnej z ruchem wskazówek zegara od lewego górnego rogu, począwszy od wyrazu $P\le10$. Wypisać sumę elementów leżących na obu przekątnych.

**Przykład:** $N=3$, $P=7\Rightarrow$ `159`.

## Pomysł i algorytm

Generujemy $N^2$ wyrazów od numeru $P$ i wpisujemy je po spirali, utrzymując cztery granice (góra, dół, lewo, prawo). Sumujemy $t[i][i]+t[i][N-1-i]$; dla nieparzystego $N$ środek liczy się raz (odejmujemy go raz).

## Krok po kroku (przejście przez kod)

Ciąg: A1 = A2 = 1, A_n = (A_{n-2} mod 10) + A_{n-1}. Wypełniamy tablicę NxN
spiralą zgodną z ruchem wskazówek zegara od lewego górnego rogu, zaczynając
od wyrazu o numerze P. Wynik: suma pól leżących na przekątnych (środek raz).

### `rozwiazanie`

```python
def rozwiazanie(n, p):
    a = [0, 1, 1]
    while len(a) < p + n * n:
        a.append(a[-2] % 10 + a[-1])
    wyrazy = iter(a[p:p + n * n])
    t = [[0] * n for _ in range(n)]
    gora, dol, lewo, prawo = 0, n - 1, 0, n - 1
    while gora <= dol and lewo <= prawo:
        for c in range(lewo, prawo + 1):
            t[gora][c] = next(wyrazy)
        gora += 1
        for r in range(gora, dol + 1):
            t[r][prawo] = next(wyrazy)
        prawo -= 1
        if gora <= dol:
            for c in range(prawo, lewo - 1, -1):
                t[dol][c] = next(wyrazy)
            dol -= 1
        if lewo <= prawo:
            for r in range(dol, gora - 1, -1):
                t[r][lewo] = next(wyrazy)
            lewo += 1
    return sum(t[i][i] + t[i][n - 1 - i] for i in range(n)) - (t[n // 2][n // 2] if n % 2 else 0)
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(N^2)$.

## Przykład

Wejście:
```
3
7
```
Wyjście:
```
159
```

## Pliki

- [`zad2.py`](zad2.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad2.cpp`](zad2.cpp) — rozwiązanie w C++17
- [`zad2.ipynb`](zad2.ipynb) — notebook z objaśnieniem krok po kroku
