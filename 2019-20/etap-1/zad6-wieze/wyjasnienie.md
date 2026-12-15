# Zadanie 6: Wieże
*Etap I, 2019/20*

## Treść

Na szachownicy $N\times N$ ($N<10^4$) stoi $M$ czarnych wież, które mogą bić się nawzajem. Wyznaczyć minimalną liczbę ruchów, po których zostanie jedna wieża.

## Pomysł i algorytm

Wieże powiązane są, gdy stoją w tym samym wierszu lub kolumnie; spójne składowe wyznaczamy DSU na wierszach i kolumnach (każda wieża łączy swój wiersz z kolumną). Składową o $k$ wieżach redukujemy do jednej w $k-1$ biciach, łącznie $M-c$ bić dla $c$ składowych. Zostaje $c$ wież w różnych wierszach i kolumnach; każde kolejne połączenie wymaga ustawienia wieży w linii z inną (1 ruch) i bicia (1 ruch): $2(c-1)$. Razem $M+c-2$.

## Krok po kroku (przejście przez kod)

Wieże w jednym wierszu/kolumnie są powiązane (graf spójnościowy, DSU na
wierszach i kolumnach). Spójną składową o k wieżach redukujemy do jednej
wieży w k-1 biciach. Z c składowych: M-c bić wewnątrz, potem łączenie c
wież stojących w osobnych wierszach i kolumnach kosztuje po 2 ruchy
(ustawienie + bicie) na każdą z c-1 wież. Razem M + c - 2.

### `rozwiazanie`

```python
def rozwiazanie(n, wiezy):
    rodzic = list(range(2 * n))  # wiersze 0..n-1, kolumny n..2n-1

    def znajdz(x):
        while rodzic[x] != x:
            rodzic[x] = rodzic[rodzic[x]]
            x = rodzic[x]
        return x

    for r, c in wiezy:
        a, b = znajdz(r), znajdz(n + c)
        if a != b:
            rodzic[a] = b
    skladowe = {znajdz(r) for r, _ in wiezy}
    return len(wiezy) + len(skladowe) - 2
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O((N+M)\alpha)$.

## Przykład

Wejście:
```
5
6
0 0
2 1
3 3
1 3
4 1
2 4
```
Wyjście:
```
7
```

## Pliki

- [`zad6.py`](zad6.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad6.cpp`](zad6.cpp) — rozwiązanie w C++17
- [`zad6.ipynb`](zad6.ipynb) — notebook z objaśnieniem krok po kroku
